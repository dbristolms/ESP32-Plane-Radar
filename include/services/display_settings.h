#pragma once

#include <cstddef>

#include "services/adsb_client.h"

namespace services::settings {

constexpr size_t kOtaPasswordMaxLen = 32;
constexpr int kTextScaleMinPercent = 80;
constexpr int kTextScaleMaxPercent = 130;
constexpr int kTextScaleDefaultPercent = 110;

constexpr bool parseDeclutterThreshold(const char* value, size_t& threshold) {
  if (value == nullptr) {
    return false;
  }
  size_t parsed = 0;
  for (size_t i = 0; value[i] != '\0'; ++i) {
    if (value[i] < '0' || value[i] > '9') {
      return false;
    }
    const size_t digit = static_cast<size_t>(value[i] - '0');
    if (parsed > (adsb::kMaxAircraft - digit) / 10) {
      return false;
    }
    parsed = parsed * 10 + digit;
  }
  threshold = parsed;
  return true;
}

/** Load persistent display and OTA settings from NVS. */
void init();

bool footerEnabled();
bool weatherEnabled();
bool temperatureFahrenheit();
bool use24HourClock();
bool alternateFlightLabels();
size_t declutterThreshold();
int textScalePercent();
bool quietHoursEnabled();
int quietHoursStartMinute();
int quietHoursEndMinute();
const char* otaPassword();

/**
 * Store web-portal values. An empty OTA password keeps the current password so
 * the portal never needs to echo the stored secret into its HTML.
 * Returns false and logs an error for invalid values or a storage failure.
 */
bool saveFromPortal(const char* footer_checkbox, const char* weather_checkbox,
                    const char* fahrenheit_checkbox,
                    const char* clock24_checkbox,
                    const char* alternate_labels_checkbox,
                    const char* declutter_threshold_value,
                    const char* text_scale_percent_value,
                    const char* ota_password_value,
                    const char* quiet_hours_checkbox,
                    const char* quiet_start_value,
                    const char* quiet_end_value);

/** Restore defaults during a full BOOT-button reset. */
void clear();

}  // namespace services::settings
