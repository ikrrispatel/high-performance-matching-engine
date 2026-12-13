#include "matching/order_book.hpp"

#include <algorithm>
#include <charconv>
#include <sstream>
#include <stdexcept>

namespace matching {

std::string OrderBook::encode_side(Side side) { return side == Side::Buy ? "B" : "S"; }

void OrderBook::add_resting(Order order) {
  if (order.side == Side::Buy) bids_[order.price].push_back(order.id);
  else asks_[order.price].push_back(order.id);
  orders_.emplace(order.id, order);
}

void OrderBook::remove_from_level(const Order& order) {
  if (order.side == Side::Buy) {
    auto level = bids_.find(order.price);
    if (level == bids_.end()) return;
    auto& queue = level->second;
    queue.erase(std::remove(queue.begin(), queue.end(), order.id), queue.end());
    if (queue.empty()) bids_.erase(level);
  } else {
    auto level = asks_.find(order.price);
    if (level == asks_.end()) return;
    auto& queue = level->second;
    queue.erase(std::remove(queue.begin(), queue.end(), order.id), queue.end());
    if (queue.empty()) asks_.erase(level);
  }
}

SubmitResult OrderBook::submit(OrderId id, Side side, OrderType type, Price price,
                               Quantity quantity) {
  if (id == 0 || quantity <= 0 || (type == OrderType::Limit && price <= 0)) {
    return {{}, 0, false};
  }
  if (orders_.contains(id)) return {{}, 0, false};

  const auto sequence = next_sequence_++;
  Quantity remaining = quantity;
  events_.push_back("S|" + std::to_string(id) + "|" + encode_side(side) + "|" +
                    (type == OrderType::Limit ? "L" : "M") + "|" + std::to_string(price) +
                    "|" + std::to_string(quantity));
  std::vector<Fill> fills;
  auto crosses = [&](Price maker_price) {
    return type == OrderType::Market ||
           (side == Side::Buy ? maker_price <= price : maker_price >= price);
  };

  while (remaining > 0) {
    auto match_level = [&](auto& levels) {
      if (levels.empty()) return false;
      auto level = levels.begin();
      if (!crosses(level->first)) return false;
      while (remaining > 0 && !level->second.empty()) {
      const OrderId maker_id = level->second.front();
      auto maker_it = orders_.find(maker_id);
      if (maker_it == orders_.end()) { level->second.pop_front(); continue; }
      Order& maker = maker_it->second;
      const Quantity traded = std::min(remaining, maker.remaining);
      fills.push_back({id, maker.id, side, maker.price, traded, next_fill_sequence_++});
      remaining -= traded;
      maker.remaining -= traded;
      events_.push_back("F|" + std::to_string(id) + "|" + std::to_string(maker.id) + "|" +
                        encode_side(side) + "|" + std::to_string(maker.price) + "|" +
                        std::to_string(traded));
      if (maker.remaining == 0) {
        orders_.erase(maker_it);
        level->second.pop_front();
      }
      }
      if (level->second.empty()) levels.erase(level);
      return true;
    };
    if (side == Side::Buy) {
      if (!match_level(asks_)) break;
    } else if (!match_level(bids_)) break;
  }

  if (remaining > 0 && type == OrderType::Limit) {
    add_resting({id, side, price, remaining, sequence});
  }
  return {std::move(fills), remaining, true};
}

bool OrderBook::cancel(OrderId id) {
  auto it = orders_.find(id);
  if (it == orders_.end()) return false;
  remove_from_level(it->second);
  orders_.erase(it);
  events_.push_back("C|" + std::to_string(id));
  return true;
}

std::vector<std::string> OrderBook::event_log() const { return events_; }

std::vector<Fill> OrderBook::replay(const std::vector<std::string>& events) {
  OrderBook fresh;
  std::vector<Fill> fills;
  for (const auto& event : events) {
    std::stringstream stream(event);
    std::string kind, field;
    std::getline(stream, kind, '|');
    std::vector<std::string> fields;
    while (std::getline(stream, field, '|')) fields.push_back(field);
    if (kind == "S" && fields.size() == 5) {
      const auto id = std::stoull(fields[0]);
      const auto side = fields[1] == "B" ? Side::Buy : Side::Sell;
      const auto type = fields[2] == "L" ? OrderType::Limit : OrderType::Market;
      fresh.submit(id, side, type, std::stoll(fields[3]), std::stoll(fields[4]));
    } else if (kind == "C" && fields.size() == 1) {
      fresh.cancel(std::stoull(fields[0]));
    }
  }
  *this = std::move(fresh);
  return fills;
}

BookStats OrderBook::stats() const {
  BookStats result{orders_.size(), bids_.size(), asks_.size(), 0, 0};
  for (const auto& [_, order] : orders_) {
    if (order.side == Side::Buy) result.bid_quantity += order.remaining;
    else result.ask_quantity += order.remaining;
  }
  return result;
}

std::optional<Price> OrderBook::best_bid() const {
  if (bids_.empty()) return std::nullopt;
  return bids_.begin()->first;
}

std::optional<Price> OrderBook::best_ask() const {
  if (asks_.empty()) return std::nullopt;
  return asks_.begin()->first;
}

}  // namespace matching

