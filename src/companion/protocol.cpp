#include "orix/companion/protocol.h"

#include <sstream>

namespace orix::companion {

std::string to_string(const TouchPhase phase) {
    switch (phase) {
        case TouchPhase::Down:
            return "down";
        case TouchPhase::Move:
            return "move";
        case TouchPhase::Up:
            return "up";
        case TouchPhase::Cancel:
            return "cancel";
    }
    return "unknown";
}

std::optional<TouchPhase> touch_phase_from_string(const std::string_view phase) {
    if (phase == "down") {
        return TouchPhase::Down;
    }
    if (phase == "move") {
        return TouchPhase::Move;
    }
    if (phase == "up") {
        return TouchPhase::Up;
    }
    if (phase == "cancel") {
        return TouchPhase::Cancel;
    }

    return std::nullopt;
}

std::string serialize_touch_event_json(const TouchEvent& event) {
    std::ostringstream out;
    out << "{"
        << "\"type\":\"touch\"," << "\"protocol_version\":\"" << event.protocol_version << "\","
        << "\"phase\":\"" << to_string(event.phase) << "\"," << "\"pointer_id\":" << event.pointer_id << ","
        << "\"x_norm\":" << event.x_norm << "," << "\"y_norm\":" << event.y_norm << ","
        << "\"pressure\":" << event.pressure << "," << "\"ts\":" << event.timestamp_ms << "}";
    return out.str();
}

}  // namespace orix::companion
