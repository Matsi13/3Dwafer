#pragma once

#include <string>
#include <vector>

namespace waf3d::model {

struct TransformerLayer {
  std::string name;
  double flops = 0.0;
  double activation_mb = 0.0;
  double memory_bw_gbps = 0.0;
  double communication_gbps = 0.0;
};

struct TransformerWorkload {
  std::string name;
  std::vector<TransformerLayer> layers;
  bool training = true;
};

TransformerWorkload make_default_transformer_workload();
TransformerWorkload load_transformer_workload_from_file(const std::string& path);

}  // namespace waf3d::model
