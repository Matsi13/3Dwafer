#pragma once

#include <memory>
#include <string>
#include <vector>

namespace waf3d::model {

struct TierRole;

enum class ComponentType {
  Compute,
  Sram,
  Dram,
  Router,
  Control,
  Support,
};

std::string to_string(ComponentType type);

class Component {
 public:
  Component(std::string name, ComponentType type, double area_mm2, double power_norm,
            std::vector<std::string> legal_roles);
  virtual ~Component() = default;

  const std::string& name() const;
  ComponentType type() const;
  double area_mm2() const;
  double power_norm() const;
  const std::vector<std::string>& legal_roles() const;
  virtual double compute_units() const;
  virtual double memory_mb() const;
  virtual double bandwidth_gbps() const;
  virtual double vertical_port_demand_gbps() const;

 protected:
  std::string name_;
  ComponentType type_;
  double area_mm2_ = 0.0;
  double power_norm_ = 0.0;
  std::vector<std::string> legal_roles_;
};

class ComputeComponent final : public Component {
 public:
  ComputeComponent(std::string name, double area_mm2, double power_norm, double compute_units,
                   double memory_mb, double bandwidth_gbps,
                   std::vector<std::string> legal_roles);
  double compute_units() const override;
  double memory_mb() const override;
  double bandwidth_gbps() const override;

 private:
  double compute_units_ = 0.0;
  double memory_mb_ = 0.0;
  double bandwidth_gbps_ = 0.0;
};

class MemoryComponent final : public Component {
 public:
  MemoryComponent(std::string name, ComponentType type, double area_mm2, double power_norm,
                  double memory_mb, double bandwidth_gbps,
                  std::vector<std::string> legal_roles);
  double memory_mb() const override;
  double bandwidth_gbps() const override;

 private:
  double memory_mb_ = 0.0;
  double bandwidth_gbps_ = 0.0;
};

class RouterComponent final : public Component {
 public:
  RouterComponent(std::string name, double area_mm2, double power_norm, double bandwidth_gbps,
                  double vertical_port_demand_gbps, std::vector<std::string> legal_roles);
  double bandwidth_gbps() const override;
  double vertical_port_demand_gbps() const override;

 private:
  double bandwidth_gbps_ = 0.0;
  double vertical_port_demand_gbps_ = 0.0;
};

bool is_legal_in_role(const Component& component, const TierRole& role);

}  // namespace waf3d::model
