#pragma once

#include <cstdint>

#include "services/adsb_client.h"

namespace services::adsb {

class AircraftTracks {
 public:
  constexpr explicit AircraftTracks(uint32_t retention_ms)
      : retention_ms_(retention_ms) {}

  constexpr size_t count() const { return count_; }
  constexpr Aircraft* data() { return aircraft_; }
  constexpr const Aircraft* data() const { return aircraft_; }
  constexpr void clear() { count_ = 0; }

  constexpr bool expire(uint32_t now) {
    bool changed = false;
    for (size_t i = 0; i < count_;) {
      if (now - last_seen_[i] >= retention_ms_) {
        erase(i);
        changed = true;
      } else {
        ++i;
      }
    }
    return changed;
  }

  constexpr void beginUpdate(uint32_t now) {
    expire(now);
    for (size_t i = 0; i < count_; ++i) {
      updated_[i] = false;
    }
  }

  constexpr bool update(const Aircraft& aircraft, uint32_t now,
                        uint32_t position_age_ms = 0) {
    if (position_age_ms >= retention_ms_) {
      return false;
    }
    size_t index = find(aircraft);
    if (index == count_) {
      if (count_ < kMaxAircraft) {
        ++count_;
      } else {
        uint32_t oldest_age = 0;
        for (size_t i = 0; i < count_; ++i) {
          const uint32_t age = now - last_seen_[i];
          if (!updated_[i] && (index == count_ || age > oldest_age)) {
            index = i;
            oldest_age = age;
          }
        }
        if (index == count_) {
          return false;
        }
      }
    }
    aircraft_[index] = aircraft;
    last_seen_[index] = now - position_age_ms;
    updated_[index] = true;
    return true;
  }

  constexpr void remove(const Aircraft& aircraft) {
    const size_t index = find(aircraft);
    if (index < count_) {
      erase(index);
    }
  }

 private:
  static constexpr bool sameString(const char* left, const char* right) {
    while (*left != '\0' && *left == *right) {
      ++left;
      ++right;
    }
    return *left == *right;
  }

  constexpr size_t find(const Aircraft& aircraft) const {
    for (size_t i = 0; i < count_; ++i) {
      if (aircraft.hex[0] != '\0') {
        if (sameString(aircraft.hex, aircraft_[i].hex)) {
          return i;
        }
      } else if (aircraft_[i].hex[0] == '\0' &&
                 aircraft.callsign[0] != '\0' &&
                 sameString(aircraft.callsign, aircraft_[i].callsign)) {
        return i;
      }
    }
    return count_;
  }

  constexpr void erase(size_t index) {
    for (size_t i = index + 1; i < count_; ++i) {
      aircraft_[i - 1] = aircraft_[i];
      last_seen_[i - 1] = last_seen_[i];
      updated_[i - 1] = updated_[i];
    }
    --count_;
  }

  uint32_t retention_ms_;
  Aircraft aircraft_[kMaxAircraft] = {};
  uint32_t last_seen_[kMaxAircraft] = {};
  bool updated_[kMaxAircraft] = {};
  size_t count_ = 0;
};

}  // namespace services::adsb
