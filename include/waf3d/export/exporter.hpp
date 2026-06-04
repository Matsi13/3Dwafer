#pragma once

#include "waf3d/model/transformer_workload.hpp"
#include "waf3d/model/wafer_candidate.hpp"

#include <filesystem>
#include <vector>

namespace waf3d::exporter {

void write_outputs(const std::vector<model::WaferCandidate>& candidates,
                   const std::filesystem::path& output_dir);
void write_network_yml(const model::WaferCandidate& candidate, const std::filesystem::path& file);
void write_logical_network_json(const model::WaferCandidate& candidate,
                                const std::filesystem::path& file);
void write_workload_txt(const model::TransformerWorkload& workload,
                        const std::filesystem::path& file);

}  // namespace waf3d::exporter
