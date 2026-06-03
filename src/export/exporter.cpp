#include "waf3d/export/exporter.hpp"

#include <filesystem>
#include <fstream>
#include <iomanip>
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

void write_summary(const std::vector<model::WaferCandidate>& candidates,
                   const fs::path& file) {
  std::ofstream out(file);
  out << "legal_candidates: " << candidates.size() << '\n';
  for (const auto& c : candidates) {
    out << "- " << c.candidate_id << "\n";
  }
}

}  // namespace

void write_outputs(const std::vector<model::WaferCandidate>& candidates,
                   const fs::path& output_dir) {
  fs::create_directories(output_dir);
  write_text_summary(candidates, output_dir / "candidates.csv");
  write_yaml_stub(candidates, output_dir / "candidates.yaml");
  write_json_stub(candidates, output_dir / "candidates.json");
  write_summary(candidates, output_dir / "summary.txt");
}

}  // namespace waf3d::exporter
