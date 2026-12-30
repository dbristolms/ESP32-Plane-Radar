#include "services/radar_location.h"

#include <cassert>

int main() {
  using services::location::validFromStrings;
  assert(validFromStrings("0", "0"));
  assert(validFromStrings("-90", "-180"));
  assert(validFromStrings("90", "180"));
  assert(validFromStrings("52.3676", "-4.9041"));
  assert(!validFromStrings(nullptr, "0"));
  assert(!validFromStrings("", "0"));
  assert(!validFromStrings("0", ""));
  assert(!validFromStrings("90.000001", "0"));
  assert(!validFromStrings("-90.000001", "0"));
  assert(!validFromStrings("0", "180.000001"));
  assert(!validFromStrings("0", "-180.000001"));
  assert(!validFromStrings("nan", "0"));
  assert(!validFromStrings("0", "inf"));
  assert(!validFromStrings("12x", "0"));
  assert(!validFromStrings("0", "not-a-number"));

  const double original_lat = services::location::lat();
  const double original_lon = services::location::lon();
  assert(!services::location::saveFromStrings("91", "0"));
  assert(services::location::lat() == original_lat);
  assert(services::location::lon() == original_lon);
}
