// DONE:
#include <random.h>

std::mt19937& Random::rng() {
  static std::mt19937 gen{std::random_device{}()};
  return gen;
}
