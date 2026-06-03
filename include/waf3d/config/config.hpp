#pragma once

#include "waf3d/model/tier.hpp"
#include "waf3d/model/technology.hpp"
#include "waf3d/model/transformer_workload.hpp"

#include <vector>

namespace waf3d::config {

struct ProjectConfig {
  model::Technology tech;
  std::vector<model::TierRole> tier_roles;
  model::TransformerWorkload workload;
};

ProjectConfig default_config();

}  // namespace waf3d::config
