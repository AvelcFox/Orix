#include "orix/companion/calibration.h"

#include <cmath>

namespace orix::companion {

namespace {

float clamp01(const float value) {
    return std::max(0.0F, std::min(1.0F, value));
}

}  // namespace

std::optional<TouchPoint> map_phone_to_emulator(float x_norm, float y_norm, const MappingConfig& config) {
    const auto& box = config.visible_region;
    if (box.width <= 0.0F || box.height <= 0.0F || config.emulated_touch.width <= 0 || config.emulated_touch.height <= 0) {
        return std::nullopt;
    }

    const auto mapped_x = (x_norm - box.x_offset) / box.width;
    const auto mapped_y = (y_norm - box.y_offset) / box.height;

    if (!config.clamp_to_bounds) {
        if (mapped_x < 0.0F || mapped_x > 1.0F || mapped_y < 0.0F || mapped_y > 1.0F) {
            return std::nullopt;
        }
    }

    const auto clamped_x = clamp01(mapped_x);
    const auto clamped_y = clamp01(mapped_y);

    const auto x_px = static_cast<std::int32_t>(std::lround(clamped_x * static_cast<float>(config.emulated_touch.width - 1)));
    const auto y_px = static_cast<std::int32_t>(std::lround(clamped_y * static_cast<float>(config.emulated_touch.height - 1)));

    return TouchPoint{x_px, y_px};
}

}  // namespace orix::companion
