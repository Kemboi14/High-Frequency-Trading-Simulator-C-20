#pragma once

#include <atomic>
#include <optional>
#include <vector>

namespace hft {

template <typename T, size_t Size> class RingBuffer {
public:
  static_assert((Size & (Size - 1)) == 0, "Size must be a power of two");

  RingBuffer() : head_(0), tail_(0) { buffer_.resize(Size); }

  bool push(const T &item) {
    size_t head = head_.load(std::memory_order_relaxed);
    size_t next_head = (head + 1) & (Size - 1);
    if (next_head == tail_.load(std::memory_order_acquire)) {
      return false; // Full
    }
    buffer_[head] = item;
    head_.store(next_head, std::memory_order_release);
    return true;
  }

  std::optional<T> pop() {
    size_t tail = tail_.load(std::memory_order_relaxed);
    if (tail == head_.load(std::memory_order_acquire)) {
      return std::nullopt; // Empty
    }
    T item = buffer_[tail];
    tail_.store((tail + 1) & (Size - 1), std::memory_order_release);
    return item;
  }

  bool empty() const {
    return head_.load(std::memory_order_acquire) ==
           tail_.load(std::memory_order_acquire);
  }

private:
  std::vector<T> buffer_;
  alignas(64) std::atomic<size_t> head_;
  alignas(64) std::atomic<size_t> tail_;
};

} // namespace hft
