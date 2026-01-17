#pragma once

#include "Strategy.h"
#include <iostream>

namespace hft {

class MarketMaker : public Strategy {
public:
  void on_market_event([[maybe_unused]] const MarketEvent &event) override {
    // Simplified logic: react to best price changes
    // std::cout << "[Strategy:MM] Event received: " << event.price <<
    // std::endl;
    (void)event; // Suppress unused parameter warning
  }

  void on_trade([[maybe_unused]] const Trade &trade) override {
    // Update inventory, adjust quotes
    // std::cout << "[Strategy:MM] Trade: Maker=" << trade.maker_id << " @ " <<
    // trade.price << std::endl;
    (void)trade; // Suppress unused parameter warning
  }

  std::string name() const override { return "MarketMaker"; }
};

} // namespace hft
