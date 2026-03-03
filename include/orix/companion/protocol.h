#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace orix::companion {

enum class TouchPhase {
    Down,
    Move,
    Up,
    Cancel,
};

struct TouchEvent {
    std::string protocol_version{"1.0"};
    std::int64_t timestamp_ms{0};
    std::int32_t pointer_id{0};
    float x_norm{0.0F};
    float y_norm{0.0F};
    float pressure{1.0F};
    TouchPhase phase{TouchPhase::Down};
};

std::string to_string(TouchPhase phase);
std::optional<TouchPhase> touch_phase_from_string(std::string_view phase);
std::string serialize_touch_event_json(const TouchEvent& event);

}  // namespace orix::companion
