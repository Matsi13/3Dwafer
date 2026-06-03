#pragma once

#include <string>
#include <vector>

namespace waf3d::model {

struct TierRole;

enum class ComponentType {
  Compute,
  Sram,
  Dram,
  Router,
  Control,
  Support,
};

std::string to_string(ComponentType type);

struct Component {
  std::string name;
  ComponentType type{};
  double area_mm2 = 0.0;
  double power_norm = 0.0;
  double compute_units = 0.0;
  double memory_mb = 0.0;
  double bandwidth_gbps = 0.0;
  double vertical_port_demand_gbps = 0.0;
  std::vector<std::string> legal_roles;
};

bool is_legal_in_role(const Component& component, const TierRole& role);

}  // namespace waf3d::model
