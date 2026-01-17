#pragma once

#include "marketdata/MarketEvent.h"
#include <functional>
#include <string>
#include <vector>

namespace hft {

class FeedHandler {
public:
  explicit FeedHandler(std::string file_path);

  // Load all events into memory (for simplicity in this simulator)
  // In a real system, this would stream or use a memory map.
  bool load();

  using EventCallback = std::function<void(const MarketEvent &)>;
  void replay(const EventCallback &callback) const;

  const std::vector<MarketEvent> &get_events() const { return events_; }

private:
  std::string file_path_;
  std::vector<MarketEvent> events_;
};

} // namespace hft
