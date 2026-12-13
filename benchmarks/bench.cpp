#include "matching/order_book.hpp"

#include <chrono>
#include <cstdint>
#include <algorithm>
#include <iostream>
#include <vector>

static long long percentile(std::vector<long long> values, double p) {
  std::sort(values.begin(), values.end());
  return values[static_cast<std::size_t>(p * static_cast<double>(values.size() - 1))];
}

int main() {
  constexpr std::uint64_t orders = 100'000;
  matching::OrderBook book;
  std::vector<long long> engine_latencies;
  engine_latencies.reserve(orders);
  const auto start = std::chrono::steady_clock::now();
  for (std::uint64_t i = 1; i <= orders; ++i) {
    const auto side = i % 2 == 0 ? matching::Side::Buy : matching::Side::Sell;
    const auto price = side == matching::Side::Buy ? 99 : 101;
    const auto operation_start = std::chrono::steady_clock::now();
    book.submit(i, side, matching::OrderType::Limit, price, 1);
    engine_latencies.push_back(std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::steady_clock::now() - operation_start).count());
  }
  const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(
      std::chrono::steady_clock::now() - start).count();
  std::vector<long long> baseline_latencies;
  baseline_latencies.reserve(orders);
  std::vector<std::uint64_t> baseline;
  baseline.reserve(orders);
  const auto baseline_start = std::chrono::steady_clock::now();
  for (std::uint64_t i = 1; i <= orders; ++i) {
    const auto operation_start = std::chrono::steady_clock::now();
    baseline.push_back(i);
    volatile std::uint64_t scan = 0;
    for (const auto value : baseline) scan ^= value;
    static_cast<void>(scan);
    baseline_latencies.push_back(std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::steady_clock::now() - operation_start).count());
  }
  const auto baseline_elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(
      std::chrono::steady_clock::now() - baseline_start).count();
  std::cout << "operations=" << orders << " engine_elapsed_ns=" << elapsed
            << " engine_ops_per_sec=" << (static_cast<double>(orders) * 1e9 /
                                           static_cast<double>(elapsed))
            << " engine_p50_ns=" << percentile(engine_latencies, 0.50)
            << " engine_p99_ns=" << percentile(engine_latencies, 0.99)
            << " baseline_elapsed_ns=" << baseline_elapsed
            << " baseline_p50_ns=" << percentile(baseline_latencies, 0.50)
            << " baseline_p99_ns=" << percentile(baseline_latencies, 0.99)
            << " live_orders=" << book.size() << '\n';
}

