#pragma once

#include <cstdint>

namespace hardware {

/** One range tap per contact, with debounced press and release. */
class TouchTap {
public:
  constexpr bool update(bool down, uint32_t now) {
    if (down != candidate_down_) {
      // A release can finish debouncing while polling is delayed.
      if (down && stable_down_ &&
          static_cast<uint32_t>(now - changed_ms_) >= 40) {
        stable_down_ = false;
      }
      candidate_down_ = down;
      changed_ms_ = now;
    }
    if (candidate_down_ == stable_down_ ||
        static_cast<uint32_t>(now - changed_ms_) < 40) {
      return false;
    }
    stable_down_ = candidate_down_;
    return stable_down_;
  }

private:
  bool candidate_down_ = false;
  bool stable_down_ = false;
  uint32_t changed_ms_ = 0;
};

}  // namespace hardware
