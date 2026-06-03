#pragma once

#include "waf3d/model/wafer_candidate.hpp"

namespace waf3d::model {

LegalityReport check_legality(const WaferCandidate& candidate);
ResourceVector extract_resources(const WaferCandidate& candidate);

}  // namespace waf3d::model
