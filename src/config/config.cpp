#include "waf3d/config/config.hpp"

namespace waf3d {
namespace config {

ProjectConfig default_config() {
  ProjectConfig cfg{};
  cfg.tech.wafer_diameter_mm = 300.0;
  cfg.tech.reticle_width_mm = 26.0;
  cfg.tech.reticle_height_mm = 33.0;
  cfg.tech.bond_pitch_um = 5.0;
  cfg.tech.per_bond_data_rate_gbps = 1.0;
  cfg.tech.overlay_nm = 80.0;
  cfg.tech.overlay_limit_nm = 100.0;
  cfg.tech.max_stack_power_norm = 5.0;
  cfg.tech.min_power_margin_norm = 0.0;
  cfg.tech.tile_survival_rate = 0.95;
  cfg.tech.usable_vertical_link_fraction = 0.25;
  cfg.tech.bond_allocation = model::BondAllocation{0.25, 0.50, 0.05, 0.10, 0.10};

  cfg.workload = model::make_default_transformer_workload();
  return cfg;
}

}  // namespace config
}  // namespace waf3d
