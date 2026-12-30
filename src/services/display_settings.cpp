#include "services/display_settings.h"

#include <Preferences.h>

#include <cctype>
#include <cstdlib>
#include <cstring>

#include "config.h"
#include "services/quiet_hours.h"

namespace services::settings {
namespace {

constexpr char kPrefsNamespace[] = "display";
constexpr char kKeyFooter[] = "footer";
constexpr char kKeyWeather[] = "weather";
constexpr char kKeyFahrenheit[] = "tempF";
constexpr char kKeyClock24[] = "time24";
constexpr char kKeyAlternateLabels[] = "altLabels";
constexpr char kKeyDeclutter[] = "declutter";
constexpr char kKeyTextScale[] = "fontPct";
constexpr char kKeyOtaPassword[] = "otaPass";
constexpr char kKeyQuietEnabled[] = "quietOn";
constexpr char kKeyQuietStart[] = "quietStart";
constexpr char kKeyQuietEnd[] = "quietEnd";

char s_ota_password[kOtaPasswordMaxLen + 1] = {};
bool s_footer_enabled = true;
bool s_weather_enabled = true;
bool s_temperature_fahrenheit = true;
bool s_use_24_hour_clock = true;
bool s_alternate_flight_labels = false;
size_t s_declutter_threshold = 0;
int s_text_scale_percent = kTextScaleDefaultPercent;
bool s_quiet_hours_enabled = false;
int s_quiet_start = quiet_hours::kDefaultStart;
int s_quiet_end = quiet_hours::kDefaultEnd;

bool checkboxChecked(const char* value) {
  if (value == nullptr || value[0] == '\0') {
    return false;
  }
  return strcmp(value, "on") == 0 || strcmp(value, "T") == 0 ||
         strcmp(value, "t") == 0 || strcmp(value, "F") == 0 ||
         strcmp(value, "f") == 0;
}

void copyCleanText(const char* value, char* out, size_t out_len) {
  if (out_len == 0) {
    return;
  }
  out[0] = '\0';
  if (value == nullptr) {
    return;
  }

  size_t written = 0;
  bool previous_space = true;
  for (size_t i = 0; value[i] != '\0' && written + 1 < out_len; ++i) {
    const unsigned char ch = static_cast<unsigned char>(value[i]);
    if (std::isspace(ch)) {
      if (!previous_space) {
        out[written++] = ' ';
        previous_space = true;
      }
      continue;
    }
    if (ch >= 32 && ch <= 126) {
      out[written++] = static_cast<char>(ch);
      previous_space = false;
    }
  }
  while (written > 0 && out[written - 1] == ' ') {
    --written;
  }
  out[written] = '\0';
}

int clampTextScalePercent(int value) {
  if (value < kTextScaleMinPercent) {
    return kTextScaleMinPercent;
  }
  if (value > kTextScaleMaxPercent) {
    return kTextScaleMaxPercent;
  }
  return value;
}

bool parseTextScalePercent(const char* value, int* result) {
  if (value == nullptr || value[0] == '\0' || result == nullptr) {
    return false;
  }

  char* end = nullptr;
  const long parsed = std::strtol(value, &end, 10);
  if (end == value) {
    return false;
  }
  while (*end != '\0' && std::isspace(static_cast<unsigned char>(*end))) {
    ++end;
  }
  if (*end != '\0') {
    return false;
  }

  *result = clampTextScalePercent(static_cast<int>(parsed));
  return true;
}

void loadDefaults() {
  copyCleanText(config::kDefaultOtaPassword, s_ota_password,
                sizeof(s_ota_password));
  s_footer_enabled = true;
  s_weather_enabled = true;
  s_temperature_fahrenheit = true;
  s_use_24_hour_clock = true;
  s_alternate_flight_labels = false;
  s_declutter_threshold = 0;
  s_text_scale_percent = kTextScaleDefaultPercent;
  s_quiet_hours_enabled = false;
  s_quiet_start = quiet_hours::kDefaultStart;
  s_quiet_end = quiet_hours::kDefaultEnd;
}

bool persist() {
  Preferences prefs;
  if (!prefs.begin(kPrefsNamespace, false)) {
    Serial.println("Display settings: could not open NVS for saving");
    return false;
  }
  bool saved = prefs.putBool(kKeyFooter, s_footer_enabled) != 0;
  saved &= prefs.putBool(kKeyWeather, s_weather_enabled) != 0;
  saved &= prefs.putBool(kKeyFahrenheit, s_temperature_fahrenheit) != 0;
  saved &= prefs.putBool(kKeyClock24, s_use_24_hour_clock) != 0;
  saved &= prefs.putBool(kKeyAlternateLabels, s_alternate_flight_labels) != 0;
  saved &= prefs.putUInt(kKeyDeclutter, s_declutter_threshold) != 0;
  saved &= prefs.putInt(kKeyTextScale, s_text_scale_percent) != 0;
  saved &= prefs.putString(kKeyOtaPassword, s_ota_password) != 0;
  saved &= prefs.putBool(kKeyQuietEnabled, s_quiet_hours_enabled) != 0;
  saved &= prefs.putInt(kKeyQuietStart, s_quiet_start) != 0;
  saved &= prefs.putInt(kKeyQuietEnd, s_quiet_end) != 0;
  prefs.end();
  if (!saved) {
    Serial.println("Display settings: could not save settings to NVS");
    return false;
  }
  return true;
}

}  // namespace

void init() {
  loadDefaults();

  Preferences prefs;
  if (!prefs.begin(kPrefsNamespace, true)) {
    return;
  }

  s_footer_enabled = prefs.getBool(kKeyFooter, true);
  s_weather_enabled = prefs.getBool(kKeyWeather, true);
  s_temperature_fahrenheit = prefs.getBool(kKeyFahrenheit, true);
  s_use_24_hour_clock = prefs.getBool(kKeyClock24, true);
  s_alternate_flight_labels = prefs.getBool(kKeyAlternateLabels, false);
  const unsigned int declutter = prefs.getUInt(kKeyDeclutter, 0);
  if (declutter <= adsb::kMaxAircraft) {
    s_declutter_threshold = declutter;
  } else {
    Serial.println("Display settings: invalid saved declutter threshold; disabling");
  }
  s_text_scale_percent = clampTextScalePercent(
      prefs.getInt(kKeyTextScale, kTextScaleDefaultPercent));
  s_quiet_hours_enabled = prefs.getBool(kKeyQuietEnabled, false);
  s_quiet_start = prefs.getInt(kKeyQuietStart, quiet_hours::kDefaultStart);
  s_quiet_end = prefs.getInt(kKeyQuietEnd, quiet_hours::kDefaultEnd);
  if (!quiet_hours::validMinute(s_quiet_start) ||
      !quiet_hours::validMinute(s_quiet_end)) {
    Serial.println("Display settings: invalid saved quiet hours; disabling");
    s_quiet_hours_enabled = false;
    s_quiet_start = quiet_hours::kDefaultStart;
    s_quiet_end = quiet_hours::kDefaultEnd;
  }

  String value = prefs.getString(kKeyOtaPassword, config::kDefaultOtaPassword);
  copyCleanText(value.c_str(), s_ota_password, sizeof(s_ota_password));
  if (s_ota_password[0] == '\0') {
    copyCleanText(config::kDefaultOtaPassword, s_ota_password,
                  sizeof(s_ota_password));
  }
  prefs.end();
}

bool footerEnabled() { return s_footer_enabled; }

bool weatherEnabled() { return s_weather_enabled; }

bool temperatureFahrenheit() { return s_temperature_fahrenheit; }

bool use24HourClock() { return s_use_24_hour_clock; }

bool alternateFlightLabels() { return s_alternate_flight_labels; }

size_t declutterThreshold() { return s_declutter_threshold; }

int textScalePercent() { return s_text_scale_percent; }

bool quietHoursEnabled() { return s_quiet_hours_enabled; }

int quietHoursStartMinute() { return s_quiet_start; }

int quietHoursEndMinute() { return s_quiet_end; }

const char* otaPassword() { return s_ota_password; }

bool saveFromPortal(const char* footer_checkbox, const char* weather_checkbox,
                    const char* fahrenheit_checkbox,
                    const char* clock24_checkbox,
                    const char* alternate_labels_checkbox,
                    const char* declutter_threshold_value,
                    const char* text_scale_percent_value,
                    const char* ota_password_value,
                    const char* quiet_hours_checkbox,
                    const char* quiet_start_value,
                    const char* quiet_end_value) {
  int quiet_start = 0;
  int quiet_end = 0;
  size_t declutter_threshold = 0;
  if (!parseDeclutterThreshold(declutter_threshold_value,
                               declutter_threshold)) {
    Serial.printf("Invalid declutter threshold: expected 0 through %u; settings not saved\n",
                  static_cast<unsigned>(adsb::kMaxAircraft));
    return false;
  }
  if (!quiet_hours::parseTime(quiet_start_value, quiet_start) ||
      !quiet_hours::parseTime(quiet_end_value, quiet_end)) {
    Serial.println(
        "Invalid quiet hours: expected 24-hour HH:MM; settings not saved");
    return false;
  }
  s_quiet_hours_enabled = checkboxChecked(quiet_hours_checkbox);
  s_quiet_start = quiet_start;
  s_quiet_end = quiet_end;
  s_footer_enabled = checkboxChecked(footer_checkbox);
  s_weather_enabled = checkboxChecked(weather_checkbox);
  s_temperature_fahrenheit = checkboxChecked(fahrenheit_checkbox);
  s_use_24_hour_clock = checkboxChecked(clock24_checkbox);
  s_alternate_flight_labels = checkboxChecked(alternate_labels_checkbox);
  s_declutter_threshold = declutter_threshold;
  int text_scale_percent = s_text_scale_percent;
  if (parseTextScalePercent(text_scale_percent_value, &text_scale_percent)) {
    s_text_scale_percent = text_scale_percent;
  }

  char password[kOtaPasswordMaxLen + 1] = {};
  copyCleanText(ota_password_value, password, sizeof(password));
  if (password[0] != '\0') {
    strncpy(s_ota_password, password, sizeof(s_ota_password) - 1);
    s_ota_password[sizeof(s_ota_password) - 1] = '\0';
  }

  if (!persist()) {
    return false;
  }
  Serial.printf("Display footer: %s, weather: %s, text: %d%%\n",
                s_footer_enabled ? "on" : "off",
                s_weather_enabled ? "on" : "off", s_text_scale_percent);
  return true;
}

void clear() {
  Preferences prefs;
  if (prefs.begin(kPrefsNamespace, false)) {
    prefs.clear();
    prefs.end();
  }
  loadDefaults();
}

}  // namespace services::settings
