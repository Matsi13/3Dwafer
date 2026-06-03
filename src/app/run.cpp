#include "waf3d/app/cli.hpp"
#include "waf3d/config/config.hpp"
#include "waf3d/export/exporter.hpp"
#include "waf3d/generator/candidate_generator.hpp"

#include <filesystem>
#include <iostream>

namespace waf3d {
namespace app {

int run(int, char**) {
  const auto candidates = generator::generate_candidates();
  exporter::write_outputs(candidates, std::filesystem::path{"outputs"});

  std::cout << "generated " << candidates.size() << " legal candidate(s)\n";
  return candidates.empty() ? 1 : 0;
}

}  // namespace app
}  // namespace waf3d
