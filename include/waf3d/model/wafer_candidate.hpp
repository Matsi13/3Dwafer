#pragma once

#include "waf3d/model/technology.hpp"
#include "waf3d/model/tier.hpp"

#include <string>
#include <vector>

namespace waf3d::model {

struct ResourceVector {
  double compute_units = 0.0;
  double memory_mb = 0.0;
  double lateral_bw_gbps = 0.0;
  double vertical_bw_gbps = 0.0;
  double thermal_headroom = 0.0;
  double power_margin = 0.0;
  double usable_tile_fraction = 0.0;
  double usable_vertical_link_fraction = 0.0;
};

struct LegalityReport {
  bool is_legal = false;
  std::vector<std::string> failed_checks;
  std::vector<std::string> warnings;
};

struct WaferCandidate {
  std::string candidate_id;
  Technology tech;
  std::vector<Tier> tiers;
  ResourceVector resource_vector{};
  LegalityReport legality{};
};

}  // namespace waf3d::model
