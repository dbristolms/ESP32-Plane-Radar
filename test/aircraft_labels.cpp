#include "ui/radar_display.h"

namespace {

constexpr services::adsb::Aircraft kRoutedAircraft = {
    0, 0, 0, 0, 0, "a3ac7a", "DAL2590", "BWI-ATL", "A321", "32975 ft"};
constexpr services::adsb::Aircraft kUnknownRouteAircraft = {
    0, 0, 0, 0, 0, "a3ac7a", "DAL2590", "", "A321", "32975 ft"};

static_assert(ui::aircraftIdentityLabel(kRoutedAircraft, true, false) ==
                  kRoutedAircraft.route,
              "Alternation must show the route in the route phase");
static_assert(ui::aircraftIdentityLabel(kRoutedAircraft, true, true) ==
                  kRoutedAircraft.callsign,
              "Alternation must show the callsign in the flight phase");
static_assert(ui::aircraftIdentityLabel(kRoutedAircraft, false, true) ==
                  kRoutedAircraft.route,
              "Disabling alternation must immediately restore the route");
static_assert(ui::aircraftIdentityLabel(kUnknownRouteAircraft, false, false) ==
                  kUnknownRouteAircraft.callsign &&
                  ui::aircraftIdentityLabel(kUnknownRouteAircraft, true, false) ==
                      kUnknownRouteAircraft.callsign &&
                  ui::aircraftIdentityLabel(kUnknownRouteAircraft, true, true) ==
                      kUnknownRouteAircraft.callsign,
              "Unknown routes must retain the callsign in either mode");

static_assert(ui::aircraftLabelsVisible(64, 0), "Zero disables decluttering");
static_assert(ui::aircraftLabelsVisible(5, 5), "Labels remain at the threshold");
static_assert(!ui::aircraftLabelsVisible(6, 5), "Labels hide above the threshold");
static_assert(ui::aircraftLabelsVisible(4, 5), "Labels return below the threshold");

}  // namespace
