#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include <opencv2/core/mat.hpp>

struct UiUpdate {
    std::optional<cv::Mat> primaryImage;
    std::optional<std::vector<std::string>> rightColumnItems;
    std::optional<std::vector<std::string>> lowerRowItems;
};

// Lock-free queue for one processing thread and one GUI thread.
class UiUpdateQueue {
public:
    [[nodiscard]] bool tryPublish(UiUpdate update);
    [[nodiscard]] bool tryConsumeLatest(UiUpdate& update);

private:
    static constexpr std::size_t kCapacity = 3;
    static constexpr std::size_t kCacheLineSize = 64;

    struct QueuePosition {
        std::atomic<std::size_t> value = 0;
        std::array<std::byte, kCacheLineSize - sizeof(value)> padding = {};
    };

    std::array<std::optional<UiUpdate>, kCapacity> slots_;
    QueuePosition writePosition_;
    QueuePosition readPosition_;
};
