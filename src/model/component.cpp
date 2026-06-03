#include "waf3d/model/component.hpp"

#include "waf3d/model/tier.hpp"

#include <algorithm>

namespace waf3d::model {

std::string to_string(ComponentType type) {
  switch (type) {
    case ComponentType::Compute:
      return "compute";
    case ComponentType::Sram:
      return "sram";
    case ComponentType::Dram:
      return "dram";
    case ComponentType::Router:
      return "router";
    case ComponentType::Control:
      return "control";
    case ComponentType::Support:
      return "support";
  }
  return "unknown";
}

bool is_legal_in_role(const Component& component, const TierRole& role) {
  const auto type_name = to_string(component.type);
  return std::find(role.allowed_component_types.begin(),
                   role.allowed_component_types.end(), type_name) !=
         role.allowed_component_types.end();
}

}  // namespace waf3d::model
