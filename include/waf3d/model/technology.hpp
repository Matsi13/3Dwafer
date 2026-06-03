#pragma once

#include <string>

namespace waf3d::model {

struct BondAllocation {
  double data_fraction = 0.25;
  double power_ground_fraction = 0.50;
  double control_test_fraction = 0.05;
  double redundant_fraction = 0.10;
  double dummy_fraction = 0.10;
};

struct Technology {
  double wafer_diameter_mm = 300.0;
  double reticle_width_mm = 26.0;
  double reticle_height_mm = 33.0;
  double bond_pitch_um = 5.0;
  double per_bond_data_rate_gbps = 1.0;
  double overlay_nm = 100.0;
  double overlay_limit_nm = 100.0;
  double max_stack_power_norm = 1.0;
  double min_power_margin_norm = 0.0;
  double tile_survival_rate = 0.95;
  double usable_vertical_link_fraction = 0.95;
  double usable_memory_fraction = 0.99;
  double usable_lateral_link_fraction = 0.99;
  BondAllocation bond_allocation{};

  double raw_bond_density_per_mm2() const;
  double usable_data_bond_density_per_mm2() const;
  double usable_vertical_bond_density_per_mm2() const;
  double available_vertical_bandwidth_gbps_per_mm2() const;
  bool overlay_is_legal() const;
  bool bond_allocation_is_legal() const;
};

}  // namespace waf3d::model
