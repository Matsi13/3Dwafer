#include "waf3d/model/component.hpp"

#include "waf3d/model/tier.hpp"

#include <algorithm>
#include <utility>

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

Component::Component(std::string name, ComponentType type, double area_mm2, double power_norm,
                     std::vector<std::string> legal_roles)
    : name_(std::move(name)), type_(type), area_mm2_(area_mm2), power_norm_(power_norm),
      legal_roles_(std::move(legal_roles)) {}

const std::string& Component::name() const { return name_; }
ComponentType Component::type() const { return type_; }
double Component::area_mm2() const { return area_mm2_; }
double Component::power_norm() const { return power_norm_; }
const std::vector<std::string>& Component::legal_roles() const { return legal_roles_; }
double Component::compute_units() const { return 0.0; }
double Component::memory_mb() const { return 0.0; }
double Component::bandwidth_gbps() const { return 0.0; }
double Component::vertical_port_demand_gbps() const { return 0.0; }

ComputeComponent::ComputeComponent(std::string name, double area_mm2, double power_norm,
                                   double compute_units, double memory_mb, double bandwidth_gbps,
                                   std::vector<std::string> legal_roles)
    : Component(std::move(name), ComponentType::Compute, area_mm2, power_norm,
                std::move(legal_roles)),
      compute_units_(compute_units), memory_mb_(memory_mb), bandwidth_gbps_(bandwidth_gbps) {}

double ComputeComponent::compute_units() const { return compute_units_; }
double ComputeComponent::memory_mb() const { return memory_mb_; }
double ComputeComponent::bandwidth_gbps() const { return bandwidth_gbps_; }

MemoryComponent::MemoryComponent(std::string name, ComponentType type, double area_mm2,
                                 double power_norm, double memory_mb, double bandwidth_gbps,
                                 std::vector<std::string> legal_roles)
    : Component(std::move(name), type, area_mm2, power_norm, std::move(legal_roles)),
      memory_mb_(memory_mb), bandwidth_gbps_(bandwidth_gbps) {}

double MemoryComponent::memory_mb() const { return memory_mb_; }
double MemoryComponent::bandwidth_gbps() const { return bandwidth_gbps_; }

RouterComponent::RouterComponent(std::string name, double area_mm2, double power_norm,
                                 double bandwidth_gbps, double vertical_port_demand_gbps,
                                 std::vector<std::string> legal_roles)
    : Component(std::move(name), ComponentType::Router, area_mm2, power_norm,
                std::move(legal_roles)),
      bandwidth_gbps_(bandwidth_gbps), vertical_port_demand_gbps_(vertical_port_demand_gbps) {}

double RouterComponent::bandwidth_gbps() const { return bandwidth_gbps_; }
double RouterComponent::vertical_port_demand_gbps() const { return vertical_port_demand_gbps_; }

bool is_legal_in_role(const Component& component, const TierRole& role) {
  const auto type_name = to_string(component.type());
  return std::find(role.allowed_component_types.begin(), role.allowed_component_types.end(),
                   type_name) != role.allowed_component_types.end();
}

}  // namespace waf3d::model
