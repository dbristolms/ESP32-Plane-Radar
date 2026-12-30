#pragma once

#include "services/adsb_client.h"

namespace ui {

constexpr bool aircraftLabelsVisible(size_t aircraft_count, size_t threshold) {
  return threshold == 0 || aircraft_count <= threshold;
}

constexpr const char* aircraftIdentityLabel(
    const services::adsb::Aircraft& plane, bool alternate_labels,
    bool show_callsign) {
  return plane.route[0] != '\0' && !(alternate_labels && show_callsign)
             ? plane.route
             : plane.callsign;
}

/** Advance label alternation after a successful ADS-B update, not a redraw. */
void radarDisplayAdvanceAircraftLabels();

/** Draw the static sonar/radar grid (black disc, green overlay, labels). */
void radarDisplayDraw();

/** Redraw aircraft only (blits cached grid; no full-screen clear). */
void radarDisplayRefreshAircraft();

}  // namespace ui
