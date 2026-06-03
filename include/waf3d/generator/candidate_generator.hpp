#pragma once

#include "waf3d/model/wafer_candidate.hpp"

#include <vector>

namespace waf3d::generator {

std::vector<waf3d::model::WaferCandidate> generate_candidates();

}  // namespace waf3d::generator
