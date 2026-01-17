#include "marketdata/FeedHandler.h"
#include <fstream>
#include <iostream>
#include <sstream>

namespace hft {

FeedHandler::FeedHandler(std::string file_path)
    : file_path_(std::move(file_path)) {}

bool FeedHandler::load() {
  std::ifstream file(file_path_);
  if (!file.is_open()) {
    std::cerr << "Failed to open market data file: " << file_path_ << std::endl;
    return false;
  }

  std::string line;
  // Skip header if needed, but let's assume no header for simplicity or check
  // it
  while (std::getline(file, line)) {
    if (line.empty() || line[0] == '#')
      continue;

    std::stringstream ss(line);
    std::string item;
    std::vector<std::string> fields;
    while (std::getline(ss, item, ',')) {
      fields.push_back(item);
    }

    if (fields.size() < 6)
      continue;

    MarketEvent event;
    event.timestamp = std::stoull(fields[0]);
    event.type = static_cast<EventType>(std::stoi(fields[1]));
    event.order_id = std::stoull(fields[2]);
    event.price = std::stoll(fields[3]);
    event.quantity = std::stoull(fields[4]);
    event.side = static_cast<Side>(std::stoi(fields[5]));

    events_.push_back(event);
  }

  std::cout << "Loaded " << events_.size() << " market events from "
            << file_path_ << std::endl;
  return true;
}

void FeedHandler::replay(const EventCallback &callback) const {
  for (const auto &event : events_) {
    callback(event);
  }
}

} // namespace hft
