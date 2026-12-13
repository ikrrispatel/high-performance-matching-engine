#include "matching/order_book.hpp"

#include <chrono>
#include <iostream>

int main() {
  matching::OrderBook book;
  book.submit(1, matching::Side::Sell, matching::OrderType::Limit, 101, 10);
  book.submit(2, matching::Side::Sell, matching::OrderType::Limit, 101, 5);
  const auto result = book.submit(3, matching::Side::Buy, matching::OrderType::Market, 0, 12);
  for (const auto& fill : result.fills)
    std::cout << "fill taker=" << fill.taker_id << " maker=" << fill.maker_id
              << " price=" << fill.price << " qty=" << fill.quantity << '\n';
  return result.remaining == 0 ? 0 : 1;
}

