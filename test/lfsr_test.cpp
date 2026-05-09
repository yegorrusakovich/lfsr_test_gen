#include "../src/lfsr.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <ranges>

TEST(LFSR, X3_X1_1_With_100_Seed_MSeqGeneration) {
  Bits const seed = {1, 0, 0};
  PolyOrders const orders = {0, 3};  // x^4 + x^1 + 1

  auto const actual = GetMSeq(orders, seed);

  auto const expected =
      std::vector{false, false, true, true, true, false, true};

  ASSERT_EQ(actual, expected);
}

TEST(LFSR, X3_X1_1_With_100_Seed_MSeqIsDuplicating) {
  Bits const seed = {1, 0, 0};
  PolyOrders const orders = {0, 3};  // x^3 + x^1 + 1

  auto const kPolyPower = *orders.begin();
  auto const kRingLength =
      static_cast<std::size_t>(std::pow(2, kPolyPower)) - 1;

  auto lfsr = LFSR{std::move(seed), std::move(orders)};

  Bits first_ring;
  first_ring.reserve(kRingLength);
  std::ranges::transform(std::views::iota(0UL, kRingLength),
                         std::back_inserter(first_ring),
                         [&lfsr](auto) { return lfsr.GetNext(); });
  Bits second_ring;
  second_ring.reserve(kRingLength);
  std::ranges::transform(std::views::iota(0UL, kRingLength),
                         std::back_inserter(second_ring),
                         [&lfsr](auto) { return lfsr.GetNext(); });

  auto const expected =
      std::vector{false, false, true, true, true, false, true};

  ASSERT_EQ(first_ring, expected);
  ASSERT_EQ(second_ring, first_ring);
}
// TODO test all M-sequence properties

TEST(LFSR, X3_X1_1_SeedFor_101_00) {
  PolyOrders const kOrders = {0, 3};
  auto const kTestVectors = std::vector{Bits{1, 0, 1}, Bits{0, 0}};
  auto const kMinSeqSize = 5;

  auto [seed, size] = FindSeedForTestVectorsCovering(kOrders, kTestVectors);

  ASSERT_EQ(kMinSeqSize, size);

  auto seq = GetMSeq(kOrders, seed, size);

  ASSERT_TRUE(std::ranges::all_of(kTestVectors, [&seq](auto const& test_vec) {
    return std::ranges::contains_subrange(seq, test_vec);
  }));
}

TEST(LFSR, X8_X6_X5_X4_X3_1_SeedFor7BitTestVectors) {
  PolyOrders const kOrders = {8, 5, 4, 3};

  auto const kTestVectors = std::vector{
      Bits{0, 1, 1, 1, 0, 0, 1}, Bits{1, 0, 1, 1, 0, 0, 1},
      Bits{0, 0, 0, 1, 0, 0, 0}, Bits{0, 0, 1, 1, 0, 0, 0},
      Bits{0, 0, 1, 1, 1, 0, 1}, Bits{0, 0, 1, 1, 0, 1, 1},
  };

  auto [seed, seq_size] = FindSeedForTestVectorsCovering(kOrders, kTestVectors);

  auto seq = GetMSeq(kOrders, seed, seq_size);

  ASSERT_TRUE(std::ranges::all_of(kTestVectors, [&seq](auto const& test_vec) {
    return std::ranges::contains_subrange(seq, test_vec);
  }));
}
