#include "services/aircraft_tracks.h"

using services::adsb::Aircraft;
using services::adsb::AircraftTracks;
using services::adsb::kMaxAircraft;

constexpr Aircraft plane(unsigned id) {
  Aircraft aircraft = {};
  for (size_t i = 0; i < 6; ++i) {
    aircraft.hex[5 - i] = "0123456789abcdef"[id % 16];
    id /= 16;
  }
  return aircraft;
}

constexpr bool survivesMissingReports() {
  AircraftTracks tracks(60000);
  tracks.beginUpdate(100);
  tracks.update(plane(1), 100);
  tracks.beginUpdate(3100);
  tracks.beginUpdate(6100);
  return tracks.count() == 1 && !tracks.expire(60099) &&
         tracks.expire(60100) && tracks.count() == 0;
}

constexpr bool updatesWithoutDuplicates() {
  AircraftTracks tracks(60000);
  tracks.update(plane(1), 100);
  Aircraft moved = plane(1);
  moved.lat = 52.5f;
  tracks.beginUpdate(3100);
  tracks.update(moved, 3100);
  return tracks.count() == 1 && tracks.data()[0].lat == 52.5f &&
         !tracks.expire(63099) && tracks.expire(63100);
}

constexpr bool respectsPositionAge() {
  AircraftTracks tracks(60000);
  tracks.update(plane(1), 10000, 5000);
  tracks.beginUpdate(20000);
  tracks.update(plane(1), 20000, 15000);
  return !tracks.expire(64999) && tracks.expire(65000) &&
         !tracks.update(plane(2), 65000, 60000) && tracks.count() == 0;
}

constexpr bool handlesClockRollover() {
  AircraftTracks tracks(60000);
  constexpr uint32_t start = UINT32_MAX - 1000;
  tracks.update(plane(1), start);
  return !tracks.expire(static_cast<uint32_t>(start + 59999)) &&
         tracks.expire(static_cast<uint32_t>(start + 60000));
}

constexpr bool removesGroundedAndClearedTracks() {
  AircraftTracks tracks(60000);
  tracks.update(plane(1), 100);
  tracks.update(plane(2), 100);
  tracks.remove(plane(1));
  if (tracks.count() != 1 || tracks.data()[0].hex[5] != '2') {
    return false;
  }
  tracks.clear();
  return tracks.count() == 0;
}

constexpr bool prioritizesFreshReportsAtCapacity() {
  AircraftTracks tracks(60000);
  for (unsigned i = 0; i < kMaxAircraft; ++i) {
    tracks.update(plane(i), 100);
  }
  if (tracks.update(plane(64), 100)) {
    return false;
  }
  tracks.beginUpdate(3100);
  tracks.update(plane(0), 3100);
  if (!tracks.update(plane(64), 3100) || tracks.count() != kMaxAircraft) {
    return false;
  }
  bool found_new = false;
  for (size_t i = 0; i < tracks.count(); ++i) {
    if (tracks.data()[i].hex[4] == '4' && tracks.data()[i].hex[5] == '0') {
      found_new = true;
    }
  }
  return found_new && tracks.data()[0].hex[5] == '0' &&
         tracks.data()[0].hex[4] == '0';
}

static_assert(survivesMissingReports(), "Keep missing planes until exactly 60 s");
static_assert(updatesWithoutDuplicates(), "Refresh one target by stable identity");
static_assert(respectsPositionAge(), "Repeated old positions must still expire");
static_assert(handlesClockRollover(), "Retention must survive millis rollover");
static_assert(removesGroundedAndClearedTracks(), "Remove explicit ground reports");
static_assert(prioritizesFreshReportsAtCapacity(), "Retained targets cannot crowd out fresh reports");
