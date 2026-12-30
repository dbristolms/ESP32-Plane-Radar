#pragma once

namespace services::quiet_hours {

constexpr int kMinutesPerDay = 24 * 60;
constexpr int kDefaultStart = 23 * 60;
constexpr int kDefaultEnd = 8 * 60;

constexpr bool validMinute(int minute) {
  return minute >= 0 && minute < kMinutesPerDay;
}

constexpr bool parseTime(const char* value, int& minute) {
  if (value == nullptr) {
    return false;
  }
  for (int i = 0; i < 5; ++i) {
    if (i == 2) {
      if (value[i] != ':') return false;
    } else if (value[i] < '0' || value[i] > '9') {
      return false;
    }
  }
  if (value[5] != '\0') return false;
  const int hour = (value[0] - '0') * 10 + value[1] - '0';
  const int minutes = (value[3] - '0') * 10 + value[4] - '0';
  if (hour > 23 || minutes > 59) return false;
  minute = hour * 60 + minutes;
  return true;
}

// Equal endpoints disable the interval rather than blanking the screen all day.
constexpr bool active(bool enabled, int start, int end, int now) {
  if (!enabled || !validMinute(start) || !validMinute(end) ||
      !validMinute(now) || start == end) {
    return false;
  }
  return start < end ? now >= start && now < end : now >= start || now < end;
}

}  // namespace services::quiet_hours
