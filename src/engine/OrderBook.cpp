#include "engine/OrderBook.h"
#include <algorithm>

namespace hft {

OrderBook::OrderBook() = default;

std::vector<Trade> OrderBook::add_order(const Order &order) {
  Order mutable_order = order;
  // 1. Try to match first
  auto trades = match(mutable_order);
  // (In a real system, trades would be published via an event pipeline)

  // 2. If remaining quantity > 0 and it's a limit order, add to book
  if (mutable_order.remaining_quantity > 0 &&
      mutable_order.type == OrderType::Limit) {
    add_to_book(mutable_order);
  }
  return trades;
}

void OrderBook::add_to_book(const Order &order) {
  if (order.side == Side::Buy) {
    auto [it, inserted] = bids_.try_emplace(order.price, order.price);
    it->second.orders.push_back(order);
    it->second.total_quantity += order.quantity;
    orders_lookup_[order.id] = {Side::Buy, order.price,
                                std::prev(it->second.orders.end())};
  } else {
    auto [it, inserted] = asks_.try_emplace(order.price, order.price);
    it->second.orders.push_back(order);
    it->second.total_quantity += order.quantity;
    orders_lookup_[order.id] = {Side::Sell, order.price,
                                std::prev(it->second.orders.end())};
  }
}

void OrderBook::cancel_order(OrderId order_id) {
  auto it = orders_lookup_.find(order_id);
  if (it == orders_lookup_.end())
    return;

  const auto &location = it->second;
  if (location.side == Side::Buy) {
    auto &level = bids_.at(location.price);
    level.total_quantity -= location.iterator->remaining_quantity;
    level.orders.erase(location.iterator);
    if (level.orders.empty())
      bids_.erase(location.price);
  } else {
    auto &level = asks_.at(location.price);
    level.total_quantity -= location.iterator->remaining_quantity;
    level.orders.erase(location.iterator);
    if (level.orders.empty())
      asks_.erase(location.price);
  }
  orders_lookup_.erase(it);
}

void OrderBook::modify_order(OrderId order_id, Quantity new_quantity) {
  auto it = orders_lookup_.find(order_id);
  if (it == orders_lookup_.end())
    return;

  auto &location = it->second;
  auto &order = *location.iterator;

  if (location.side == Side::Buy) {
    auto &level = bids_.at(location.price);
    level.total_quantity -= order.remaining_quantity;
    order.quantity = new_quantity;
    order.remaining_quantity = new_quantity;
    level.total_quantity += new_quantity;
  } else {
    auto &level = asks_.at(location.price);
    level.total_quantity -= order.remaining_quantity;
    order.quantity = new_quantity;
    order.remaining_quantity = new_quantity;
    level.total_quantity += new_quantity;
  }
}

std::vector<Trade> OrderBook::match(Order &incoming_order) {
  std::vector<Trade> trades;

  if (incoming_order.side == Side::Buy) {
    // Match against asks (ascending)
    while (incoming_order.remaining_quantity > 0 && !asks_.empty()) {
      auto &best_ask_level = asks_.begin()->second;
      if (incoming_order.type == OrderType::Limit &&
          incoming_order.price < best_ask_level.price)
        break;

      auto order_it = best_ask_level.orders.begin();
      while (order_it != best_ask_level.orders.end() &&
             incoming_order.remaining_quantity > 0) {
        Order &maker_order = *order_it;
        Quantity fill_qty = std::min(incoming_order.remaining_quantity,
                                     maker_order.remaining_quantity);

        trades.push_back({maker_order.id, incoming_order.id, maker_order.price,
                          fill_qty, Side::Buy, 0 /* timestamp */});

        incoming_order.remaining_quantity -= fill_qty;
        maker_order.remaining_quantity -= fill_qty;
        best_ask_level.total_quantity -= fill_qty;

        if (maker_order.is_filled()) {
          orders_lookup_.erase(maker_order.id);
          order_it = best_ask_level.orders.erase(order_it);
        } else {
          break; // Maker order not fully filled, but taker is
        }
      }

      if (best_ask_level.orders.empty()) {
        asks_.erase(asks_.begin());
      } else {
        break; // Taker is filled
      }
    }
  } else {
    // Match against bids (descending)
    while (incoming_order.remaining_quantity > 0 && !bids_.empty()) {
      auto &best_bid_level = bids_.begin()->second;
      if (incoming_order.type == OrderType::Limit &&
          incoming_order.price > best_bid_level.price)
        break;

      auto order_it = best_bid_level.orders.begin();
      while (order_it != best_bid_level.orders.end() &&
             incoming_order.remaining_quantity > 0) {
        Order &maker_order = *order_it;
        Quantity fill_qty = std::min(incoming_order.remaining_quantity,
                                     maker_order.remaining_quantity);

        trades.push_back({maker_order.id, incoming_order.id, maker_order.price,
                          fill_qty, Side::Sell, 0 /* timestamp */});

        incoming_order.remaining_quantity -= fill_qty;
        maker_order.remaining_quantity -= fill_qty;
        best_bid_level.total_quantity -= fill_qty;

        if (maker_order.is_filled()) {
          orders_lookup_.erase(maker_order.id);
          order_it = best_bid_level.orders.erase(order_it);
        } else {
          break;
        }
      }

      if (best_bid_level.orders.empty()) {
        bids_.erase(bids_.begin());
      } else {
        break;
      }
    }
  }
  return trades;
}

Price OrderBook::get_best_bid() const {
  return bids_.empty() ? 0 : bids_.begin()->first;
}

Price OrderBook::get_best_ask() const {
  return asks_.empty() ? 0 : asks_.begin()->first;
}

} // namespace hft
