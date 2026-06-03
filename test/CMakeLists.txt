add_executable(waf3d_tests
  test_model.cpp
)

target_link_libraries(waf3d_tests PRIVATE waf3d_core)
add_test(NAME waf3d_tests COMMAND waf3d_tests)
