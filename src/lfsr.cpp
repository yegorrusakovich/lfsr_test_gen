#include "lfsr.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <ranges>

bool LFSR::GetNext() {
  auto const res = static_cast<bool>(register_.back());
  auto new_bit = res;
  // first index for poly power
  std::ranges::for_each(
      std::ranges::next(xor_indexes_.cbegin()), xor_indexes_.cend(),
      [this, &new_bit](auto index) { new_bit ^= register_[index]; });

  // imitation of shift register
  std::shift_right(register_.begin(), register_.end(), 1);
  register_.front() = new_bit;

  return res;
}

std::size_t LFSR::GetOrder() const { return register_.size(); }

Bits GetMSeq(PolyOrders poly_orders, Bits seed,
             std::optional<std::size_t> size) {
  auto const kPolyPower = *poly_orders.begin();
  auto const kRingLength =
      size ? *size : static_cast<std::size_t>(std::pow(2, kPolyPower)) - 1;

  auto lfsr = LFSR{std::move(seed), std::move(poly_orders)};

  Bits res;
  res.reserve(kRingLength);
  std::ranges::transform(std::views::iota(0UL, kRingLength),
                         std::back_inserter(res),
                         [&lfsr](auto) { return lfsr.GetNext(); });
  return res;
}

namespace {

Bits GenerateDefaultSeed(PolyOrders poly_orders) {
  auto const kPolyPower = *poly_orders.begin();
  auto res = Bits(kPolyPower, false);
  res.front() = true;
  return res;
}

std::size_t FindMaxLenOfTestVector(std::vector<Bits> const& test_vectors) {
  std::size_t res = 0;
  std::ranges::for_each(test_vectors, [&res](auto const& vec) {
    res = std::max(res, vec.size());
  });
  return res;
}

}  // namespace

std::pair<Bits, std::size_t> FindSeedForTestVectorsCovering(
    PolyOrders lfsr_poly_orders, std::vector<Bits> test_vectors) {
  auto const kLfsrSize = *lfsr_poly_orders.begin();
  auto mseq = GetMSeq(lfsr_poly_orders, GenerateDefaultSeed(lfsr_poly_orders));
  auto const kMSeqLen = mseq.size();
  auto const kUniqueTestVecCount = test_vectors.size();

  auto extension_len = FindMaxLenOfTestVector(test_vectors);
  // TODO maybe extension_len - 1?
  mseq.insert(mseq.cend(), mseq.begin(), mseq.begin() + extension_len);

  auto test_vectors_occurences =
      std::vector<std::vector<std::size_t>>(test_vectors.size());

  for (auto j = 0z; j < test_vectors.size(); ++j) {
    auto const& test_vec = test_vectors[j];
    auto const kTestVecSize = test_vec.size();
    for (auto i = 0z; i < kMSeqLen; i++) {
      auto mseq_subrange = std::ranges::subrange(
          mseq.cbegin() + i, mseq.cbegin() + i + kTestVecSize);
      // TODO not optimal
      if (std::ranges::equal(test_vec, mseq_subrange))
        test_vectors_occurences[j].emplace_back(i);
    }
  }

  struct Occure {
    std::size_t index;
    std::size_t pos;
    auto operator<=>(Occure const& other) const { return pos <=> other.pos; }
    bool operator==(Occure const& other) const { return pos == other.pos; }
  };

  // test_vector index => start in ring
  std::vector<Occure> test_vectors_occurences_ring;
  for (auto i = 0z; i < test_vectors_occurences.size(); i++) {
    std::ranges::for_each(
        test_vectors_occurences[i],
        [i, &test_vectors_occurences_ring](auto const occure) {
          test_vectors_occurences_ring.emplace_back(i, occure);
        });
  }

  std::ranges::sort(test_vectors_occurences_ring);

  auto const kOccurenceCount = test_vectors_occurences_ring.size();
  for (auto i = 0z; i < kOccurenceCount; i++) {
    auto occure = test_vectors_occurences_ring[i];
    occure.pos += kMSeqLen;
    test_vectors_occurences_ring.emplace_back(occure);
  }

  auto left = 0z;
  auto unique_test_vec_count = 0z;
  auto best_ticks_count = std::numeric_limits<std::size_t>::max();
  auto best_start_pos = 0z;
  auto corresponding_vec = 0z;

  std::vector<std::size_t> freq(kUniqueTestVecCount, 0);
  for (auto right = 0z; right < test_vectors_occurences_ring.size(); right++) {
    auto vec_index = test_vectors_occurences_ring[right].index;
    if (freq[vec_index] == 0) unique_test_vec_count++;
    freq[vec_index] += 1;

    while (unique_test_vec_count == kUniqueTestVecCount) {
      auto start = test_vectors_occurences_ring[left].pos;
      auto end = test_vectors_occurences_ring[right].pos +
                 test_vectors[test_vectors_occurences_ring[right].index].size();
      if (start < kMSeqLen) {
        auto ticks_count = end - start;
        if (ticks_count < best_ticks_count) {
          best_ticks_count = ticks_count;
          best_start_pos = start;
          corresponding_vec = test_vectors_occurences_ring[left].index;
        }
      }

      auto left_vec_index = test_vectors_occurences_ring[left].index;
      freq[left_vec_index] -= 1;
      if (freq[left_vec_index] == 0) unique_test_vec_count -= 1;

      left += 1;
    }
  }

  auto res = Bits{};
  res.reserve(kLfsrSize);
  std::ranges::copy(mseq.cbegin() + best_start_pos,
                    mseq.cbegin() + best_start_pos + kLfsrSize,
                    std::back_inserter(res));
  std::reverse(res.begin(), res.end());
  return {res, best_ticks_count};
}
