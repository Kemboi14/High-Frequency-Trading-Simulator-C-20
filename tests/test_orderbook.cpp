#include "engine/OrderBook.h"
#include <cassert>
#include <fstream>
#include <iostream>

using namespace hft;

std::ofstream log_file("test_log.txt");

void test_order_add_and_match() {
  log_file << "Starting OrderBook test..." << std::endl;
  OrderBook book;

  log_file << "Adding sell order 1 at 100 qty 10" << std::endl;
  Order sell_order{1, 100, 10, 10, Side::Sell, OrderType::Limit, 1000};
  book.add_order(sell_order);

  log_file << "Best ask: " << book.get_best_ask() << std::endl;
  assert(book.get_best_ask() == 100);

  log_file << "Adding buy order 2 at 100 qty 5" << std::endl;
  Order buy_order{2, 100, 5, 5, Side::Buy, OrderType::Limit, 1100};
  book.add_order(buy_order);

  log_file << "Checking total quantity at 100" << std::endl;
  auto asks = book.get_asks();
  if (asks.find(100) == asks.end()) {
    log_file << "ERROR: Level 100 missing from asks!" << std::endl;
    return;
  }
  log_file << "Total quantity at 100: " << asks.at(100).total_quantity
           << std::endl;
  assert(asks.at(100).total_quantity == 5);

  log_file << "Adding buy order 3 at 105 qty 10" << std::endl;
  Order buy_order2{3, 105, 10, 10, Side::Buy, OrderType::Limit, 1200};
  book.add_order(buy_order2);

  log_file << "Best ask after matching buy 3: " << book.get_best_ask()
           << std::endl;
  assert(book.get_best_ask() == 0);

  log_file << "Best bid after matching buy 3: " << book.get_best_bid()
           << std::endl;
  assert(book.get_best_bid() == 105);

  log_file << "Test completed successfully!" << std::endl;
}

int main() {
  test_order_add_and_match();
  return 0;
}
