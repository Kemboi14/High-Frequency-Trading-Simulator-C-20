#include "engine/MatchingEngine.h"

namespace hft {

MatchingEngine::MatchingEngine() = default;

std::vector<Trade> MatchingEngine::process_order(const Order &order) {
  return order_book_.add_order(order);
}

void MatchingEngine::cancel_order(OrderId order_id) {
  order_book_.cancel_order(order_id);
}

void MatchingEngine::modify_order(OrderId order_id, Quantity new_quantity) {
  order_book_.modify_order(order_id, new_quantity);
}

} // namespace hft
