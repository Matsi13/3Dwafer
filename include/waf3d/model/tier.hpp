#pragma once

#include "waf3d/model/component.hpp"

#include <memory>
#include <string>
#include <vector>

namespace waf3d::model {

struct TierRole {
  std::string name;
  std::vector<std::string> allowed_component_types;
  bool allows_active_logic = true;
  double power_density_scale = 1.0;
};

struct Tier {
  int tier_id = 0;
  TierRole role;
  std::vector<std::shared_ptr<Component>> components;
  double die_width_mm = 0.0;
  double die_height_mm = 0.0;
  double local_d2d_bandwidth_gbps = 0.0;

  double area_mm2() const;
  double compute_units() const;
  double memory_mb() const;
  double power_norm() const;
  double bandwidth_gbps() const;
  bool is_component_legal(const Component& component) const;
};

}  // namespace waf3d::model
