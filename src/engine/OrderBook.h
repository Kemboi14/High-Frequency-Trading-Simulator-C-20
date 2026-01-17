#pragma once

#include "engine/Order.h"
#include "engine/Trade.h"
#include <list>
#include <map>
#include <unordered_map>
#include <vector>

namespace hft {

struct LimitLevel {
  Price price;
  Quantity total_quantity;
  std::list<Order> orders;

  LimitLevel(Price p) : price(p), total_quantity(0) {}
};

class OrderBook {
public:
  OrderBook();

  // Core operations
  std::vector<Trade> add_order(const Order &order);
  void cancel_order(OrderId order_id);
  void modify_order(OrderId order_id, Quantity new_quantity);

  // Matching
  std::vector<Trade> match(Order &incoming_order);

  // Getters for analytics
  Price get_best_bid() const;
  Price get_best_ask() const;
  const std::map<Price, LimitLevel, std::greater<Price>> &get_bids() const {
    return bids_;
  }
  const std::map<Price, LimitLevel, std::less<Price>> &get_asks() const {
    return asks_;
  }

private:
  // Key is price. Bids are sorted descending, Asks ascending.
  std::map<Price, LimitLevel, std::greater<Price>> bids_;
  std::map<Price, LimitLevel, std::less<Price>> asks_;

  // Fast lookup for cancel/modify
  struct OrderLocation {
    Side side;
    Price price;
    std::list<Order>::iterator iterator;
  };
  std::unordered_map<OrderId, OrderLocation> orders_lookup_;

  void add_to_book(const Order &order);
};

} // namespace hft
