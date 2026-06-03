/**
 * @file ui_update.h
 * @brief Non-blocking producer-to-GUI update handoff types.
 */

#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include <opencv2/core/mat.hpp>

/**
 * @brief Optional image/list payload moved from processing code to the GUI.
 */
struct UiUpdate {
    ///< Optional primary image; immutable after publishing.
    std::optional<cv::Mat> primaryImage;

    ///< Optional replacement items for the right text column.
    std::optional<std::vector<std::string>> rightColumnItems;

    ///< Optional replacement items for the lower text section.
    std::optional<std::vector<std::string>> lowerRowItems;
};

/**
 * @brief Lock-free queue for one processing thread and one GUI thread.
 *
 * Publishing never blocks; a full queue rejects the update so the producer can
 * drop it and continue processing.
 */
class UiUpdateQueue {
public:
    /**
     * @brief Attempts to publish an update from the producer thread.
     * @param update Payload to move into the queue.
     * @return True when queued; false when the queue is full.
     */
    [[nodiscard]] bool tryPublish(UiUpdate update);

    /**
     * @brief Consumes the newest pending update on the GUI thread.
     * @param update Receives the newest queued payload when available.
     * @return True when an update was consumed.
     */
    [[nodiscard]] bool tryConsumeLatest(UiUpdate& update);

private:
    static constexpr std::size_t kCapacity = 3;
    static constexpr std::size_t kCacheLineSize = 64;

    /**
     * @brief Separates hot atomic positions to avoid producer/consumer sharing.
     */
    struct QueuePosition {
        std::atomic<std::size_t> value = 0;
        std::array<std::byte, kCacheLineSize - sizeof(value)> padding = {};
    };

    std::array<std::optional<UiUpdate>, kCapacity> slots_;
    QueuePosition writePosition_;
    QueuePosition readPosition_;
};
