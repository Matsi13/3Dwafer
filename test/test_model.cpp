#include "waf3d/generator/candidate_generator.hpp"

int main() {
  auto candidates = waf3d::generator::generate_candidates();
  return candidates.empty() ? 1 : 0;
}
