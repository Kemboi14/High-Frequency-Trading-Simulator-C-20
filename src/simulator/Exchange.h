#pragma once

#include "concurrency/RingBuffer.h"
#include "engine/MatchingEngine.h"
#include "latency/LatencyTracker.h"
#include "marketdata/FeedHandler.h"
#include "simulator/Clock.h"
#include "strategy/Strategy.h"
#include <memory>
#include <vector>

namespace hft {

class Exchange {
public:
  Exchange();

  void add_strategy(std::unique_ptr<Strategy> strategy);
  void load_market_data(const std::string &file_path);

  void run();
  void export_results(const std::string &file_path);

private:
  Clock clock_;
  MatchingEngine matching_engine_;
  FeedHandler feed_handler_;
  LatencyTracker tracker_;
  std::vector<Trade> trades_;
  std::vector<std::unique_ptr<Strategy>> strategies_;

  // Event pipeline: Queue of market events to be processed
  RingBuffer<MarketEvent, 1024> event_queue_;

  void process_event(const MarketEvent &event);
};

} // namespace hft
