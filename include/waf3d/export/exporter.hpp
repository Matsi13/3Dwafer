#pragma once

#include "waf3d/model/wafer_candidate.hpp"

#include <filesystem>
#include <vector>

namespace waf3d::exporter {

void write_outputs(const std::vector<model::WaferCandidate>& candidates,
                   const std::filesystem::path& output_dir);

}  // namespace waf3d::exporter
