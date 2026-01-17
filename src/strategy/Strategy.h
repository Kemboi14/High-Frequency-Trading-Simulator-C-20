#pragma once

#include "concurrency/RingBuffer.h"
#include "engine/Trade.h"
#include "marketdata/MarketEvent.h"
#include <string>

namespace hft {

class Strategy {
public:
  virtual ~Strategy() = default;

  // Callbacks from the exchange/simulator
  virtual void on_market_event(const MarketEvent &event) = 0;
  virtual void on_trade(const Trade &trade) = 0;

  // Get strategy name
  virtual std::string name() const = 0;
};

} // namespace hft
