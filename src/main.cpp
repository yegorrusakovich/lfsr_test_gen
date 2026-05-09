#include <algorithm>
#include <fstream>
#include <iostream>
#include <ranges>
#include <sstream>
#include <string>
#include <vector>

#include "lfsr.hpp"

int main(int argc, char** argv) {
  if (argc != 2) {
    std::cerr << *argv << " <config path>\n";
    return 1;
  }

  auto input = std::ifstream{argv[1]};

  PolyOrders orders;
  std::vector<Bits> test_vectors;

  /// first line poly high power, next orders (should be decreased by one), than
  /// all lines test vectors
  enum ConfigStage { kPolyHighOrder, kPolyOrders, kTestVectors };

  ConfigStage config_stage = kPolyHighOrder;
  for (std::string line; std::getline(input, line);) {
    auto line_stream = std::istringstream{line};
    switch (config_stage) {
      case kPolyHighOrder: {
        auto high_order = 0z;
        line_stream >> high_order;
        orders.emplace(high_order);
        config_stage = kPolyOrders;
        break;
      }
      case kPolyOrders:
        for (auto order = 0z; line_stream;) {
          line_stream >> order;
          orders.emplace(order - 1);
        }
        config_stage = kTestVectors;
        break;
      case kTestVectors: {
        Bits test_vector;
        for (auto bit = false; line_stream;) {
          line_stream >> bit;
          test_vector.emplace_back(bit);
        }
        test_vectors.emplace_back(std::move(test_vector));
      }
    }
  }

  auto const [seed, size] =
      FindSeedForTestVectorsCovering(orders, test_vectors);

  auto const print_bit = [](bool bit) { std::cout << bit << " "; };

  std::cout << "Seed: ";
  std::ranges::for_each(seed, print_bit);
  std::cout << "\nMin ticks count: " << size << "\n";

  std::cout << "Sufficient sequence: ";

  auto seq = GetMSeq(orders, seed, size);

  std::ranges::for_each(seq, print_bit);

  std::cout << "\n";

  std::ranges::for_each(test_vectors, [&seq, &print_bit](auto const& test_vec) {
    if (std::ranges::contains_subrange(seq, test_vec))
      std::cout << "Contains: ";
    else
      std::cout << "Miss";
    std::ranges::for_each(test_vec, print_bit);
    std::cout << "\n";
  });

  return 0;
}
