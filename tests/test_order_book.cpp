#include "matching/order_book.hpp"

#include <cassert>
#include <iostream>

using namespace matching;

void price_time_priority() {
  OrderBook book;
  book.submit(1, Side::Sell, OrderType::Limit, 101, 4);
  book.submit(2, Side::Sell, OrderType::Limit, 100, 3);
  book.submit(3, Side::Sell, OrderType::Limit, 100, 5);
  auto result = book.submit(4, Side::Buy, OrderType::Market, 0, 9);
  assert(result.fills.size() == 3);
  assert(result.fills[0].maker_id == 2 && result.fills[0].quantity == 3);
  assert(result.fills[1].maker_id == 3 && result.fills[1].quantity == 5);
  assert(result.fills[2].maker_id == 1 && result.fills[2].quantity == 1);
}

void limit_cross_and_cancel() {
  OrderBook book;
  book.submit(1, Side::Buy, OrderType::Limit, 99, 10);
  book.submit(2, Side::Sell, OrderType::Limit, 100, 7);
  auto result = book.submit(3, Side::Sell, OrderType::Limit, 99, 4);
  assert(result.fills.size() == 1 && result.fills[0].price == 99 && result.remaining == 0);
  assert(book.cancel(2));
  assert(!book.cancel(2));
  assert(book.cancel(1));
  assert(book.stats().live_orders == 0);
}

void invalid_and_replay() {
  OrderBook book;
  assert(!book.submit(0, Side::Buy, OrderType::Limit, 10, 1).accepted);
  assert(!book.submit(1, Side::Buy, OrderType::Limit, 0, 1).accepted);
  book.submit(1, Side::Buy, OrderType::Limit, 10, 3);
  book.submit(2, Side::Sell, OrderType::Limit, 12, 2);
  const auto log = book.event_log();
  OrderBook replayed;
  replayed.replay(log);
  assert(replayed.best_bid() == book.best_bid());
  assert(replayed.best_ask() == book.best_ask());
  assert(replayed.stats().bid_quantity == book.stats().bid_quantity);
}

int main() {
  price_time_priority();
  limit_cross_and_cancel();
  invalid_and_replay();
  std::cout << "all matching-engine tests passed\n";
}

