#include "services/quiet_hours.h"

using services::quiet_hours::active;
using services::quiet_hours::parseTime;

static_assert(active(true, 23 * 60, 8 * 60, 23 * 60), "Start is inclusive");
static_assert(active(true, 23 * 60, 8 * 60, 0), "Interval crosses midnight");
static_assert(active(true, 23 * 60, 8 * 60, 8 * 60 - 1), "Before wake time");
static_assert(!active(true, 23 * 60, 8 * 60, 8 * 60), "End is exclusive");
static_assert(!active(true, 23 * 60, 8 * 60, 12 * 60), "Awake during day");
static_assert(active(true, 8 * 60, 17 * 60, 8 * 60), "Same-day start");
static_assert(!active(true, 8 * 60, 17 * 60, 17 * 60), "Same-day end");
static_assert(!active(true, 8 * 60, 17 * 60, 0), "Outside same-day interval");
static_assert(!active(false, 23 * 60, 8 * 60, 0), "Disabled schedule");
static_assert(!active(true, 0, 0, 0), "Matching times disable quiet hours");
static_assert(!active(true, 0, 60, -1), "Unknown local time must not sleep");
static_assert(!active(true, -1, 60, 0), "Invalid start must not sleep");
static_assert(!active(true, 0, 1440, 0), "Invalid end must not sleep");

constexpr bool parsesTimes() {
  int minute = -1;
  return parseTime("23:00", minute) && minute == 1380 &&
         parseTime("08:00", minute) && minute == 480 &&
         parseTime("00:00", minute) && minute == 0 &&
         parseTime("23:59", minute) && minute == 1439;
}

constexpr bool rejectsInvalidTimes() {
  int minute = 123;
  return !parseTime(nullptr, minute) && !parseTime("", minute) &&
         !parseTime("0", minute) && !parseTime("08:", minute) &&
         !parseTime("8:00", minute) && !parseTime("24:00", minute) &&
         !parseTime("23:60", minute) && !parseTime("-1:00", minute) &&
         !parseTime("08:00x", minute) && !parseTime("08:00:00", minute) &&
         !parseTime("ab:cd", minute) && minute == 123;
}

static_assert(parsesTimes(), "Parse 24-hour HH:MM times including midnight");
static_assert(rejectsInvalidTimes(), "Reject malformed times without mutation");
