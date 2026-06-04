#include "waf3d/model/transformer_workload.hpp"

#include <fstream>
#include <sstream>

namespace waf3d::model {

TransformerWorkload make_default_transformer_workload() {
  TransformerWorkload workload{};
  workload.name = "llm_transformer_v1";
  workload.training = true;
  workload.layers = {
      {"embedding", 120.0e9, 2048.0, 900.0, 250.0},
      {"attention_0", 220.0e9, 3072.0, 1100.0, 400.0},
      {"mlp_0", 260.0e9, 4096.0, 1300.0, 300.0},
      {"attention_1", 220.0e9, 3072.0, 1100.0, 400.0},
      {"mlp_1", 260.0e9, 4096.0, 1300.0, 300.0},
      {"output_head", 80.0e9, 1024.0, 700.0, 150.0},
  };
  return workload;
}

TransformerWorkload load_transformer_workload_from_file(const std::string& path) {
  std::ifstream in(path);
  if (!in) {
    return make_default_transformer_workload();
  }

  TransformerWorkload workload{};
  workload.name = "layer_config_workload";

  std::string line;
  while (std::getline(in, line)) {
    if (line.empty() || line[0] == '#') {
      continue;
    }
    std::istringstream iss(line);
    TransformerLayer layer{};
    if (iss >> layer.name >> layer.flops >> layer.activation_mb >> layer.memory_bw_gbps >> layer.communication_gbps) {
      workload.layers.push_back(layer);
    }
  }

  if (workload.layers.empty()) {
    return make_default_transformer_workload();
  }
  return workload;
}

}  // namespace waf3d::model
