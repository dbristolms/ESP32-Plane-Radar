/**
 * Plane Radar — WiFi setup, then radar UI on the round GC9A01 display.
 */

#include <Arduino.h>
#include <WiFi.h>

#include "config.h"
#include "hardware/display.h"
#include "services/adsb_client.h"
#include "services/display_settings.h"
#include "services/ota_update.h"
#include "services/quiet_hours.h"
#include "services/radar_location.h"
#include "services/weather_time.h"
#include "services/wifi_setup.h"
#include "ui/radar_display.h"
#include "ui/radar_range.h"
#include "ui/status_screens.h"

namespace {

bool g_radar_visible = false;
unsigned long g_wifi_down_since = 0;
unsigned long g_last_reconnect_ms = 0;
unsigned long g_last_adsb_fetch_ms = 0;

void updateQuietHours() {
  int minute = 0;
  const bool sleeping =
      services::weather::localMinuteOfDay(minute) &&
      services::quiet_hours::active(
          services::settings::quietHoursEnabled(),
          services::settings::quietHoursStartMinute(),
          services::settings::quietHoursEndMinute(), minute);
  if (sleeping != displayIsSleeping()) {
    displaySetSleeping(sleeping);
    g_radar_visible = false;
    g_last_adsb_fetch_ms = millis() - config::kAdsbFetchIntervalMs;
    Serial.printf("Quiet hours: screen %s\n", sleeping ? "off" : "on");
  }
}

void pollServices() {
  wifiLoop();
  updateQuietHours();
}

void showRadarIfConnected() {
  if (WiFi.status() != WL_CONNECTED) {
    g_radar_visible = false;
    return;
  }
  services::weather::begin();
  if (services::settings::quietHoursEnabled() && !services::weather::valid()) {
    services::weather::refreshIfDue(services::location::lat(),
                                    services::location::lon());
  }
  updateQuietHours();
  if (displayIsSleeping()) {
    return;
  }
  ui::radarDisplayDraw();
  g_radar_visible = true;
}

void onRangeTap() {
  ui::radar::rangeNext();
  char range_label[12];
  ui::radar::formatCurrentRing3Label(range_label, sizeof(range_label));
  Serial.printf("Range: %s (outer ~%.0f km)\n", range_label,
                ui::radar::rangeCurrent().outer_km);

  if (g_radar_visible && WiFi.status() == WL_CONNECTED) {
    ui::radarDisplayDraw();
  }
}

void handleBootButton() {
  bootButtonPollLongPress();
  if (bootButtonConsumeTap() && !displayIsSleeping()) {
    onRangeTap();
  }
  if (displayConsumeTouchTap() && g_radar_visible &&
      WiFi.status() == WL_CONNECTED && !services::ota::inProgress()) {
    onRangeTap();
  }
}

void fetchAndDrawAircraft() {
  const float fetch_km = ui::radar::fetchRadiusKm();
  if (!services::adsb::fetchUpdate(services::location::lat(),
                                   services::location::lon(), fetch_km)) {
    ui::radarDisplayRefreshAircraft();
    handleBootButton();
    return;
  }
  ui::radarDisplayAdvanceAircraftLabels();
  ui::radarDisplayRefreshAircraft();
  handleBootButton();
}

}  // namespace

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println();
  Serial.println("Plane Radar");

  bootButtonInit();
  displayInit();
  if (wifiShowsSetupScreenOnBoot()) {
    statusScreenPortal();
  }
  services::location::init();
  ui::radar::rangeInit();
  services::settings::init();
  services::adsb::setPollFn(pollServices);
  services::weather::setPollFn(pollServices);

  if (wifiSetupConnect()) {
    showRadarIfConnected();
  }
}

void loop() {
  updateQuietHours();
  handleBootButton();
  pollServices();

  if (services::ota::inProgress()) {
    delay(10);
    return;
  }

  if (services::adsb::expireStale() && g_radar_visible) {
    ui::radarDisplayRefreshAircraft();
  }

  if (WiFi.status() != WL_CONNECTED) {
    if (g_radar_visible) {
      Serial.println("WiFi lost — will reconnect");
      g_radar_visible = false;
    }

    if (g_wifi_down_since == 0) {
      g_wifi_down_since = millis();
    }

    const unsigned long down_ms = millis() - g_wifi_down_since;
    if (down_ms >= config::kWifiDownGraceMs &&
        millis() - g_last_reconnect_ms >= config::kWifiReconnectIntervalMs) {
      g_last_reconnect_ms = millis();
      if (wifiReconnect()) {
        g_wifi_down_since = 0;
        showRadarIfConnected();
      }
    }
  } else {
    g_wifi_down_since = 0;
    if (displayIsSleeping()) {
      // Keep the timezone offset current without fetching or rendering aircraft.
      services::weather::refreshIfDue(services::location::lat(),
                                      services::location::lon());
      updateQuietHours();
    } else if (!g_radar_visible) {
      showRadarIfConnected();
    } else if (millis() - g_last_adsb_fetch_ms >= config::kAdsbFetchIntervalMs) {
      fetchAndDrawAircraft();
      g_last_adsb_fetch_ms = millis();
    } else if (services::weather::refreshIfDue(
                   services::location::lat(), services::location::lon())) {
      ui::radarDisplayRefreshAircraft();
    } else if (!displayIsSleeping() && services::adsb::enrichOnePending()) {
      ui::radarDisplayRefreshAircraft();
    }
  }

  delay(10);
}
