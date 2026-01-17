#include "simulator/Exchange.h"
#include <fstream>
#include <iostream>

namespace hft {

Exchange::Exchange() : feed_handler_("") {}

void Exchange::add_strategy(std::unique_ptr<Strategy> strategy) {
  strategies_.push_back(std::move(strategy));
}

void Exchange::load_market_data(const std::string &file_path) {
  feed_handler_ = FeedHandler(file_path);
  feed_handler_.load();
}

void Exchange::run() {
  std::cout << "[Exchange] Starting simulation..." << std::endl;

  feed_handler_.replay([this](const MarketEvent &event) {
    // Push to ring buffer (simulating network/queue latency)
    if (!event_queue_.push(event)) {
      std::cerr << "[Exchange] Event queue full!" << std::endl;
    }

    // In this deterministic simulator, we process immediately
    auto queued_event = event_queue_.pop();
    if (queued_event) {
      process_event(*queued_event);
    }
  });

  std::cout << "[Exchange] Simulation finished." << std::endl;

  auto stats = tracker_.get_stats();
  std::cout << "--- Performance Stats ---" << std::endl;
  std::cout << "Count: " << stats.count << std::endl;
  std::cout << "Mean:  " << stats.mean << " ns" << std::endl;
  std::cout << "p50:   " << stats.p50 << " ns" << std::endl;
  std::cout << "p95:   " << stats.p95 << " ns" << std::endl;
  std::cout << "p99:   " << stats.p99 << " ns" << std::endl;
}

void Exchange::process_event(const MarketEvent &event) {
  clock_.set_time(event.timestamp);

  // Update matching engine
  Order order{event.order_id, event.price,      event.quantity, event.quantity,
              event.side,     OrderType::Limit, event.timestamp};

  std::vector<Trade> trades;
  if (event.type == EventType::Add) {
    auto start = std::chrono::high_resolution_clock::now();
    trades = matching_engine_.process_order(order);
    auto end = std::chrono::high_resolution_clock::now();
    tracker_.record_latency(
        std::chrono::duration_cast<std::chrono::nanoseconds>(end - start)
            .count());
  } else if (event.type == EventType::Cancel) {
    matching_engine_.cancel_order(event.order_id);
  } else if (event.type == EventType::Modify) {
    matching_engine_.modify_order(event.order_id, event.quantity);
  } else if (event.type == EventType::Trade) {
    // A trade happened in the market data, we could use this for signals
    // std::cout << "[Exchange] Market Trade: " << event.price << " x " <<
    // event.quantity << std::endl;
  }

  // Notify strategies
  for (auto &strategy : strategies_) {
    strategy->on_market_event(event);
    for (const auto &trade : trades) {
      strategy->on_trade(trade);
      trades_.push_back(trade);
    }
  }
}

void Exchange::export_results(const std::string &file_path) {
  std::ofstream file(file_path);
  if (!file.is_open()) {
    std::cerr << "Failed to open export file: " << file_path << std::endl;
    return;
  }

  auto stats = tracker_.get_stats();

  file << "{\n";
  file << "  \"latency\": {\n";
  file << "    \"count\": " << stats.count << ",\n";
  file << "    \"mean\": " << stats.mean << ",\n";
  file << "    \"p50\": " << stats.p50 << ",\n";
  file << "    \"p95\": " << stats.p95 << ",\n";
  file << "    \"p99\": " << stats.p99 << "\n";
  file << "  },\n";

  // Export Order Book State
  const auto &ob = matching_engine_.get_order_book();
  file << "  \"order_book\": {\n";
  file << "    \"bids\": [\n";
  bool first_level = true;
  for (const auto &[price, level] : ob.get_bids()) {
    if (!first_level)
      file << ",\n";
    file << "      {\"price\": " << price
         << ", \"quantity\": " << level.total_quantity << "}";
    first_level = false;
  }
  file << "\n    ],\n";
  file << "    \"asks\": [\n";
  first_level = true;
  for (const auto &[price, level] : ob.get_asks()) {
    if (!first_level)
      file << ",\n";
    file << "      {\"price\": " << price
         << ", \"quantity\": " << level.total_quantity << "}";
    first_level = false;
  }
  file << "\n    ]\n";
  file << "  },\n";

  // Export Trades
  file << "  \"trades\": [\n";
  for (size_t i = 0; i < trades_.size(); ++i) {
    const auto &trade = trades_[i];
    file << "    {\n";
    file << "      \"maker_id\": " << trade.maker_id << ",\n";
    file << "      \"taker_id\": " << trade.taker_id << ",\n";
    file << "      \"price\": " << trade.price << ",\n";
    file << "      \"quantity\": " << trade.quantity << ",\n";
    file << "      \"side\": " << (trade.taker_side == Side::Buy ? 0 : 1)
         << ",\n";
    file << "      \"timestamp\": " << trade.timestamp << "\n";
    file << "    }" << (i == trades_.size() - 1 ? "" : ",") << "\n";
  }
  file << "  ]\n";
  file << "}\n";

  std::cout << "[Exchange] Results exported to " << file_path << std::endl;
}

} // namespace hft
