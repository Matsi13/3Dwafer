#include "waf3d/export/exporter.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>

namespace waf3d::exporter {
namespace fs = std::filesystem;

namespace {

void write_text_summary(const std::vector<model::WaferCandidate>& candidates,
                        const fs::path& file) {
  std::ofstream out(file);
  out << "candidate_id,is_legal,compute_units,memory_mb,lateral_bw_gbps,vertical_bw_gbps,thermal_headroom,power_margin\n";
  for (const auto& c : candidates) {
    out << c.candidate_id << ',' << (c.legality.is_legal ? "true" : "false") << ','
        << c.resource_vector.compute_units << ',' << c.resource_vector.memory_mb << ','
        << c.resource_vector.lateral_bw_gbps << ',' << c.resource_vector.vertical_bw_gbps << ','
        << c.resource_vector.thermal_headroom << ',' << c.resource_vector.power_margin << '\n';
  }
}

void write_yaml_stub(const std::vector<model::WaferCandidate>& candidates, const fs::path& file) {
  std::ofstream out(file);
  for (const auto& c : candidates) {
    out << "- candidate_id: " << c.candidate_id << "\n";
    out << "  legal: " << (c.legality.is_legal ? "true" : "false") << "\n";
    out << "  tiers: " << c.tiers.size() << "\n";
  }
}

void write_json_stub(const std::vector<model::WaferCandidate>& candidates, const fs::path& file) {
  std::ofstream out(file);
  out << "[\n";
  for (std::size_t i = 0; i < candidates.size(); ++i) {
    const auto& c = candidates[i];
    out << "  {\"candidate_id\": \"" << c.candidate_id << "\", \"legal\": "
        << (c.legality.is_legal ? "true" : "false") << "}";
    out << (i + 1 == candidates.size() ? "\n" : ",\n");
  }
  out << "]\n";
}

void write_summary(const std::vector<model::WaferCandidate>& candidates, const fs::path& file) {
  std::ofstream out(file);
  out << "legal_candidates: " << candidates.size() << '\n';
  for (const auto& c : candidates) {
    out << "- " << c.candidate_id << "\n";
  }
}

}  // namespace

void write_workload_txt(const model::TransformerWorkload& workload, const fs::path& file) {
  std::ofstream out(file);
  out << "# name training flops activation_mb memory_bw_gbps communication_gbps\n";
  for (const auto& layer : workload.layers) {
    out << layer.name << ' ' << layer.flops << ' ' << layer.activation_mb << ' '
        << layer.memory_bw_gbps << ' ' << layer.communication_gbps << '\n';
  }
}

void write_logical_network_json(const model::WaferCandidate& candidate, const fs::path& file) {
  std::ofstream out(file);
  const int columns = candidate.tiers.empty() ? 0 : 1;
  const int rows = static_cast<int>(candidate.tiers.size());
  out << "{\n  \"logical-dims\": [\"" << columns << "\", \"" << rows << "\"]\n}\n";
}

void write_network_yml(const model::WaferCandidate& candidate, const fs::path& file) {
  std::ofstream out(file);
  const int rows = candidate.tiers.empty() ? 0 : 1;
  const int columns = static_cast<int>(candidate.tiers.size());
  const auto bw = candidate.resource_vector.vertical_bw_gbps / 4.0;
  out << "topology: [Ring, Ring]\n";
  out << "npus_count: [" << columns << ", " << rows << "]\n";
  out << "bandwidth: [" << bw << ", " << bw << "]\n";
  out << "latency: [10.0, 10.0]\n";
}

void write_outputs(const std::vector<model::WaferCandidate>& candidates,
                   const fs::path& output_dir) {
  fs::create_directories(output_dir);
  write_text_summary(candidates, output_dir / "candidates.csv");
  write_yaml_stub(candidates, output_dir / "candidates.yaml");
  write_json_stub(candidates, output_dir / "candidates.json");
  write_summary(candidates, output_dir / "summary.txt");
  if (!candidates.empty()) {
    write_network_yml(candidates.front(), output_dir / "network.yml");
    write_logical_network_json(candidates.front(), output_dir / "logical_network.json");
  }
}

}  // namespace waf3d::exporter
