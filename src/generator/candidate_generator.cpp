#include "waf3d/model/legality.hpp"
#include "waf3d/model/transformer_workload.hpp"

#include <memory>

namespace waf3d {
namespace generator {

namespace model = waf3d::model;

namespace {

std::shared_ptr<model::Component> make_compute_component() {
  return std::make_shared<model::ComputeComponent>("compute_core", 10.0, 1.0, 128.0, 64.0,
                                                   50.0, std::vector<std::string>{"compute"});
}

std::shared_ptr<model::Component> make_local_sram_component() {
  return std::make_shared<model::MemoryComponent>("local_sram", model::ComponentType::Sram,
                                                   4.0, 0.2, 512.0, 25.0,
                                                   std::vector<std::string>{"compute"});
}

std::shared_ptr<model::Component> make_memory_component() {
  return std::make_shared<model::MemoryComponent>("memory_array", model::ComponentType::Dram,
                                                   12.0, 0.3, 2048.0, 10.0,
                                                   std::vector<std::string>{"memory"});
}

std::shared_ptr<model::Component> make_router_component() {
  return std::make_shared<model::RouterComponent>("d2d_router", 1.5, 0.1, 80.0, 0.0,
                                                   std::vector<std::string>{"compute", "memory"});
}

model::Tier make_compute_tier(const model::TierRole& role) {
  model::Tier tier{};
  tier.tier_id = 0;
  tier.role = role;
  tier.die_width_mm = 26.0;
  tier.die_height_mm = 33.0;
  tier.local_d2d_bandwidth_gbps = 2000.0;
  tier.components = {make_compute_component(), make_local_sram_component(), make_router_component()};
  return tier;
}

model::Tier make_memory_tier(const model::TierRole& role) {
  model::Tier tier{};
  tier.tier_id = 1;
  tier.role = role;
  tier.die_width_mm = 26.0;
  tier.die_height_mm = 33.0;
  tier.local_d2d_bandwidth_gbps = 1200.0;
  tier.components = {make_memory_component(), make_router_component()};
  return tier;
}

}  // namespace

std::vector<model::WaferCandidate> generate_candidates() {
  const model::TierRole compute_role{"compute", {"compute", "sram", "router"}, true, 1.0};
  const model::TierRole memory_role{"memory", {"dram", "sram", "router", "control", "support"}, false, 0.6};

  model::WaferCandidate candidate{};
  candidate.candidate_id = "w2w_v1_aligned_2tier";
  candidate.tech.wafer_diameter_mm = 300.0;
  candidate.tech.reticle_width_mm = 26.0;
  candidate.tech.reticle_height_mm = 33.0;
  candidate.tech.bond_pitch_um = 5.0;
  candidate.tech.per_bond_data_rate_gbps = 1.0;
  candidate.tech.overlay_nm = 80.0;
  candidate.tech.overlay_limit_nm = 100.0;
  candidate.tech.max_stack_power_norm = 5.0;
  candidate.tech.min_power_margin_norm = 0.0;
  candidate.tech.tile_survival_rate = 0.95;
  candidate.tech.usable_vertical_link_fraction = 0.25;
  candidate.tech.bond_allocation = model::BondAllocation{0.25, 0.50, 0.05, 0.10, 0.10};

  candidate.tiers = {make_compute_tier(compute_role), make_memory_tier(memory_role)};
  candidate.resource_vector = model::extract_resources(candidate);
  candidate.legality = model::check_legality(candidate);

  if (!candidate.legality.is_legal) {
    return {};
  }

  return {candidate};
}

}  // namespace generator
}  // namespace waf3d
