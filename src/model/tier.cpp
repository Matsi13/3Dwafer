#include "waf3d/model/tier.hpp"

namespace waf3d::model {

double Tier::area_mm2() const { return die_width_mm * die_height_mm; }

double Tier::compute_units() const {
  double total = 0.0;
  for (const auto& c : components) total += c->compute_units();
  return total;
}

double Tier::memory_mb() const {
  double total = 0.0;
  for (const auto& c : components) total += c->memory_mb();
  return total;
}

double Tier::power_norm() const {
  double total = 0.0;
  for (const auto& c : components) total += c->power_norm();
  return total * role.power_density_scale;
}

double Tier::bandwidth_gbps() const {
  double total = 0.0;
  for (const auto& c : components) total += c->bandwidth_gbps();
  return total + local_d2d_bandwidth_gbps;
}

bool Tier::is_component_legal(const Component& component) const {
  return is_legal_in_role(component, role);
}

}  // namespace waf3d::model
