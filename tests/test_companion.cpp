#include "orix/companion/calibration.h"
#include "orix/companion/protocol.h"

#include <cassert>
#include <string>

using namespace orix::companion;

int main() {
    {
        const MappingConfig config{
            .emulated_touch = {320, 240},
            .visible_region = {0.1F, 0.2F, 0.8F, 0.6F},
            .clamp_to_bounds = false,
        };
        const auto point = map_phone_to_emulator(0.5F, 0.5F, config);
        assert(point.has_value());
        assert(point->x >= 0 && point->x < 320);
        assert(point->y >= 0 && point->y < 240);
    }

    {
        const MappingConfig config{
            .emulated_touch = {320, 240},
            .visible_region = {0.1F, 0.2F, 0.8F, 0.6F},
            .clamp_to_bounds = false,
        };
        const auto point = map_phone_to_emulator(0.0F, 0.0F, config);
        assert(!point.has_value());
    }

    {
        TouchEvent event{};
        event.timestamp_ms = 123;
        event.pointer_id = 4;
        event.x_norm = 0.25F;
        event.y_norm = 0.75F;
        event.phase = TouchPhase::Move;

        const std::string payload = serialize_touch_event_json(event);
        assert(payload.find("\"phase\":\"move\"") != std::string::npos);
        assert(payload.find("\"pointer_id\":4") != std::string::npos);
    }

    return 0;
}
