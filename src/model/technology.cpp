#include "waf3d/model/technology.hpp"

#include <cmath>

namespace waf3d::model {

double Technology::raw_bond_density_per_mm2() const {
  const auto pitch_mm = bond_pitch_um / 1000.0;
  return 1.0 / (pitch_mm * pitch_mm);
}

double Technology::usable_data_bond_density_per_mm2() const {
  return raw_bond_density_per_mm2() * bond_allocation.data_fraction;
}

double Technology::usable_vertical_bond_density_per_mm2() const {
  return usable_data_bond_density_per_mm2() * usable_vertical_link_fraction;
}

double Technology::available_vertical_bandwidth_gbps_per_mm2() const {
  return usable_vertical_bond_density_per_mm2() * per_bond_data_rate_gbps;
}

bool Technology::overlay_is_legal() const { return overlay_nm <= overlay_limit_nm; }

bool Technology::bond_allocation_is_legal() const {
  const auto total = bond_allocation.data_fraction + bond_allocation.power_ground_fraction +
                     bond_allocation.control_test_fraction + bond_allocation.redundant_fraction +
                     bond_allocation.dummy_fraction;
  return total <= 1.0 + 1e-9;
}

}  // namespace waf3d::model
