#pragma once

#include <cstddef>

namespace services::weather {

using PollFn = void (*)();

/** Start UTC NTP synchronization. Safe to call after every reconnect. */
void begin();
void setPollFn(PollFn fn);

/**
 * Refresh current conditions and the location's UTC offset when due.
 * Returns true only when displayable data changed.
 */
bool refreshIfDue(double latitude, double longitude, bool force = false);

bool valid();
/** Local minute of day, available only after clock and location offset are known. */
bool localMinuteOfDay(int& minute);
void formatWeatherLine(char* out, size_t out_len);
void formatDateTimeLine(char* out, size_t out_len);

}  // namespace services::weather
