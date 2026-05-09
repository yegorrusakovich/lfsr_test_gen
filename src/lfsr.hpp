#pragma once

#include <optional>
#include <set>
#include <vector>

/// greater, cause need to traverse in reverse index order
using PolyOrders = std::set<std::size_t, std::greater<std::size_t>>;
using Bits = std::vector<bool>;

/// LFSR with out xors
/// @note very straightforward implementation
class LFSR {
 public:
  LFSR(Bits seed, PolyOrders poly_orders)
      : register_{std::move(seed)}, xor_indexes_{std::move(poly_orders)} {}

  bool GetNext();
  std::size_t GetOrder() const;

 private:
  Bits register_;
  PolyOrders xor_indexes_;
};

Bits GetMSeq(PolyOrders poly_orders, Bits seed,
             std::optional<std::size_t> size = {});

/// @return seed and size of interval in M-sequence that covers test_vectors
std::pair<Bits, std::size_t> FindSeedForTestVectorsCovering(
    PolyOrders lfsr_poly_orders, std::vector<Bits> test_vectors);
