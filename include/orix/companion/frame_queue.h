#pragma once

#include <condition_variable>
#include <cstdint>
#include <mutex>
#include <optional>
#include <vector>

namespace orix::companion {

struct FramePacket {
    std::int64_t timestamp_ms{0};
    std::vector<std::uint8_t> bytes;
};

// Single-slot queue for low-latency streaming.
// Always keeps the newest frame and drops older data under pressure.
class LatestFrameQueue {
public:
    void push(FramePacket frame) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            latest_ = std::move(frame);
        }
        cv_.notify_one();
    }

    std::optional<FramePacket> pop_latest() {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!latest_.has_value()) {
            return std::nullopt;
        }

        auto out = std::move(latest_);
        latest_.reset();
        return out;
    }

    std::optional<FramePacket> wait_and_pop_latest() {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [&]() { return latest_.has_value(); });
        auto out = std::move(latest_);
        latest_.reset();
        return out;
    }

private:
    std::mutex mutex_;
    std::condition_variable cv_;
    std::optional<FramePacket> latest_;
};

}  // namespace orix::companion
