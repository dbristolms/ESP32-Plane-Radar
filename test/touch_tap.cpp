#include "hardware/touch_tap.h"

constexpr bool rejectsNoiseAndRepeatedHold() {
  hardware::TouchTap tap;
  return !tap.update(false, 0) && !tap.update(true, 100) &&
         !tap.update(true, 139) && !tap.update(false, 140) &&
         !tap.update(true, 150) && tap.update(true, 190) &&
         !tap.update(true, 5000) && !tap.update(false, 5010) &&
         !tap.update(true, 5030) && !tap.update(true, 5070);
}

constexpr bool rearmsAfterRelease() {
  hardware::TouchTap tap;
  return !tap.update(true, 100) && tap.update(true, 140) &&
         !tap.update(false, 200) && !tap.update(false, 240) &&
         !tap.update(true, 300) && tap.update(true, 340);
}

constexpr bool handlesClockRollover() {
  hardware::TouchTap tap;
  return !tap.update(true, UINT32_MAX - 20) &&
         !tap.update(true, 18) && tap.update(true, 19) &&
         !tap.update(true, 100);
}

constexpr bool rearmsAfterDelayedPoll() {
  hardware::TouchTap tap;
  return !tap.update(true, 100) && tap.update(true, 140) &&
         !tap.update(false, 200) && !tap.update(true, 300) &&
         tap.update(true, 340);
}

constexpr bool ignoresShortRelease() {
  hardware::TouchTap tap;
  return !tap.update(true, 100) && tap.update(true, 140) &&
         !tap.update(false, 200) && !tap.update(true, 239) &&
         !tap.update(true, 300);
}

constexpr bool rearmsAcrossClockRollover() {
  hardware::TouchTap tap;
  return !tap.update(true, UINT32_MAX - 100) &&
         tap.update(true, UINT32_MAX - 60) &&
         !tap.update(false, UINT32_MAX - 20) &&
         !tap.update(true, 19) && tap.update(true, 59);
}

static_assert(rejectsNoiseAndRepeatedHold(), "Touch must debounce and fire once");
static_assert(rearmsAfterRelease(), "A released touch must allow another tap");
static_assert(handlesClockRollover(), "Touch debounce must survive millis wrap");
static_assert(rearmsAfterDelayedPoll(), "A delayed poll must not lose the next tap");
static_assert(ignoresShortRelease(), "A short release must not rearm the touch");
static_assert(rearmsAcrossClockRollover(), "Release debounce must survive millis wrap");
