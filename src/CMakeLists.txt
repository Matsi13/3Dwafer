add_library(waf3d_core
  config/config.cpp
  model/component.cpp
  model/tier.cpp
  model/wafer_candidate.cpp
  model/technology.cpp
  model/legality.cpp
  model/transformer_workload.cpp
  export/exporter.cpp
  generator/candidate_generator.cpp
)

target_include_directories(waf3d_core PUBLIC ${PROJECT_SOURCE_DIR}/include)

add_library(waf3d_app
  app/run.cpp
)

target_link_libraries(waf3d_app PUBLIC waf3d_core)
