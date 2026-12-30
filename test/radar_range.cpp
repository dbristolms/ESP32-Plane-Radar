#include "ui/radar_range.h"

constexpr bool wrapsRangePresets() {
  for (size_t start = 0; start < ui::radar::kRangePresetCount; ++start) {
    size_t index = start;
    for (size_t i = 0; i < ui::radar::kRangePresetCount; ++i) {
      index = ui::radar::nextRangeIndex(index);
    }
    if (index != start) {
      return false;
    }
  }
  return true;
}

static_assert(wrapsRangePresets(), "Every range preset must cycle back to itself");
static_assert(ui::radar::nextRangeIndex(ui::radar::kRangePresetCount - 1) == 0,
              "The widest range must wrap to the closest range");
