#include "services/display_settings.h"

constexpr bool acceptsThresholds() {
  size_t threshold = 99;
  return services::settings::parseDeclutterThreshold("", threshold) &&
         threshold == 0 &&
         services::settings::parseDeclutterThreshold("0", threshold) &&
         threshold == 0 &&
         services::settings::parseDeclutterThreshold("5", threshold) &&
         threshold == 5 &&
         services::settings::parseDeclutterThreshold("64", threshold) &&
         threshold == 64;
}

constexpr bool rejectsInvalidThresholds() {
  size_t threshold = 5;
  return !services::settings::parseDeclutterThreshold(nullptr, threshold) &&
         !services::settings::parseDeclutterThreshold("-1", threshold) &&
         !services::settings::parseDeclutterThreshold("1.5", threshold) &&
         !services::settings::parseDeclutterThreshold("65", threshold) &&
         !services::settings::parseDeclutterThreshold("999999999999999999", threshold) &&
         threshold == 5;
}

static_assert(acceptsThresholds(), "Parse valid and disabled thresholds");
static_assert(rejectsInvalidThresholds(), "Reject invalid thresholds without mutation");
