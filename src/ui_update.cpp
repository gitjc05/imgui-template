/**
 * @file ui_update.cpp
 * @brief Single-producer/single-consumer UI update queue implementation.
 */

#include "ui_update.h"

#include <utility>

static_assert(std::atomic<std::size_t>::is_always_lock_free);

bool UiUpdateQueue::tryPublish(UiUpdate update) {
    const std::size_t writePosition = writePosition_.value.load(std::memory_order_relaxed);
    const std::size_t readPosition = readPosition_.value.load(std::memory_order_acquire);
    if (writePosition - readPosition >= kCapacity) {
        return false;
    }

    slots_[writePosition % kCapacity].emplace(std::move(update));
    writePosition_.value.store(writePosition + 1, std::memory_order_release);
    return true;
}

bool UiUpdateQueue::tryConsumeLatest(UiUpdate& update) {
    std::size_t readPosition = readPosition_.value.load(std::memory_order_relaxed);
    const std::size_t writePosition = writePosition_.value.load(std::memory_order_acquire);
    if (readPosition == writePosition) {
        return false;
    }

    while (readPosition + 1 != writePosition) {
        ++readPosition;
    }

    std::optional<UiUpdate>& slot = slots_[readPosition % kCapacity];
    update = std::move(*slot);
    slot.reset();
    ++readPosition;

    readPosition_.value.store(readPosition, std::memory_order_release);
    return true;
}
