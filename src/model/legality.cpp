#include "waf3d/model/legality.hpp"

#include <numeric>

namespace waf3d::model {

namespace {

bool has_required_tiers(const WaferCandidate& candidate) {
  return candidate.tiers.size() == 2;
}

}  // namespace

ResourceVector extract_resources(const WaferCandidate& candidate) {
  ResourceVector rv{};
  double total_area = 0.0;
  for (const auto& tier : candidate.tiers) {
    rv.compute_units += tier.compute_units();
    rv.memory_mb += tier.memory_mb();
    rv.lateral_bw_gbps += tier.local_d2d_bandwidth_gbps;
    rv.power_margin += tier.role.power_density_scale;
    total_area += tier.area_mm2();
  }

  rv.vertical_bw_gbps = candidate.tech.available_vertical_bandwidth_gbps_per_mm2() * total_area;
  rv.usable_tile_fraction = candidate.tech.tile_survival_rate;
  rv.usable_vertical_link_fraction = candidate.tech.usable_vertical_link_fraction;
  rv.thermal_headroom = candidate.tech.max_stack_power_norm -
                        std::accumulate(candidate.tiers.begin(), candidate.tiers.end(), 0.0,
                                        [](double sum, const Tier& tier) {
                                          return sum + tier.power_norm();
                                        });
  rv.power_margin = candidate.tech.max_stack_power_norm -
                    std::accumulate(candidate.tiers.begin(), candidate.tiers.end(), 0.0,
                                    [](double sum, const Tier& tier) { return sum + tier.power_norm(); });
  return rv;
}

LegalityReport check_legality(const WaferCandidate& candidate) {
  LegalityReport report{};
  report.is_legal = true;

  if (!has_required_tiers(candidate)) {
    report.is_legal = false;
    report.failed_checks.push_back("requires_two_tiers");
  }

  if (!candidate.tech.bond_allocation_is_legal()) {
    report.is_legal = false;
    report.failed_checks.push_back("bond_allocation_invalid");
  }

  if (!candidate.tech.overlay_is_legal()) {
    report.is_legal = false;
    report.failed_checks.push_back("overlay_exceeds_limit");
  }

  for (const auto& tier : candidate.tiers) {
    for (const auto& component : tier.components) {
      if (!tier.is_component_legal(component)) {
        report.is_legal = false;
        report.failed_checks.push_back("component_illegal_for_tier_role");
      }
    }
  }

  const auto resources = extract_resources(candidate);
  if (resources.thermal_headroom < 0.0) {
    report.is_legal = false;
    report.failed_checks.push_back("thermal_headroom_negative");
  }
  if (resources.power_margin < candidate.tech.min_power_margin_norm) {
    report.is_legal = false;
    report.failed_checks.push_back("power_margin_too_low");
  }

  return report;
}

}  // namespace waf3d::model
