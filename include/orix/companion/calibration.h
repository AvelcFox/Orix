#pragma once

#include <algorithm>
#include <cstdint>
#include <optional>

namespace orix::companion {

struct ScreenSize {
    std::int32_t width{0};
    std::int32_t height{0};
};

struct Letterbox {
    float x_offset{0.0F};
    float y_offset{0.0F};
    float width{1.0F};
    float height{1.0F};
};

struct MappingConfig {
    ScreenSize emulated_touch{320, 240};
    Letterbox visible_region{};
    bool clamp_to_bounds{true};
};

struct TouchPoint {
    std::int32_t x{0};
    std::int32_t y{0};
};

std::optional<TouchPoint> map_phone_to_emulator(float x_norm, float y_norm, const MappingConfig& config);

}  // namespace orix::companion
