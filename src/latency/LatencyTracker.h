#pragma once

#include <algorithm>
#include <chrono>
#include <numeric>
#include <vector>

namespace hft {

class LatencyTracker {
public:
  void record_latency(uint64_t nanoseconds) {
    latencies_.push_back(nanoseconds);
  }

  struct Stats {
    double p50;
    double p95;
    double p99;
    double mean;
    size_t count;
  };

  Stats get_stats() {
    if (latencies_.empty())
      return {0, 0, 0, 0, 0};

    std::vector<uint64_t> sorted = latencies_;
    std::sort(sorted.begin(), sorted.end());

    Stats s;
    s.count = sorted.size();
    s.p50 = static_cast<double>(sorted[s.count * 0.50]);
    s.p95 = static_cast<double>(sorted[s.count * 0.95]);
    s.p99 = static_cast<double>(sorted[s.count * 0.99]);
    s.mean = std::accumulate(sorted.begin(), sorted.end(), 0.0) / s.count;
    return s;
  }

private:
  std::vector<uint64_t> latencies_;
};

} // namespace hft
