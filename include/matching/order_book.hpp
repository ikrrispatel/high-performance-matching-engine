#pragma once

#include <cstdint>
#include <deque>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace matching {

using OrderId = std::uint64_t;
using Price = std::int64_t;
using Quantity = std::int64_t;

enum class Side { Buy, Sell };
enum class OrderType { Limit, Market };

struct Order {
  OrderId id{};
  Side side{};
  Price price{};
  Quantity remaining{};
  std::uint64_t sequence{};
};

struct Fill {
  OrderId taker_id{};
  OrderId maker_id{};
  Side taker_side{};
  Price price{};
  Quantity quantity{};
  std::uint64_t sequence{};
};

struct SubmitResult {
  std::vector<Fill> fills;
  Quantity remaining{};
  bool accepted{true};
};

struct BookStats {
  std::size_t live_orders{};
  std::size_t bid_levels{};
  std::size_t ask_levels{};
  Quantity bid_quantity{};
  Quantity ask_quantity{};
};

class OrderBook {
 public:
  SubmitResult submit(OrderId id, Side side, OrderType type, Price price,
                      Quantity quantity);
  bool cancel(OrderId id);
  std::vector<Fill> replay(const std::vector<std::string>& events);
  std::vector<std::string> event_log() const;
  BookStats stats() const;
  std::optional<Price> best_bid() const;
  std::optional<Price> best_ask() const;
  std::size_t size() const { return orders_.size(); }

 private:
  using Level = std::deque<OrderId>;
  std::map<Price, Level, std::greater<Price>> bids_;
  std::map<Price, Level> asks_;
  std::unordered_map<OrderId, Order> orders_;
  std::vector<std::string> events_;
  std::uint64_t next_sequence_{1};
  std::uint64_t next_fill_sequence_{1};

  void add_resting(Order order);
  void remove_from_level(const Order& order);
  static std::string encode_side(Side side);
};

}  // namespace matching

