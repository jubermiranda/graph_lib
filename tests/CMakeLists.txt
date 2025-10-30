find_package(GTest REQUIRED)
include(GoogleTest)

add_executable(test_${PROJECT_NAME}
  test_template.cxx
)

target_link_libraries(test_${PROJECT_NAME}
  PRIVATE
    GTest::gtest_main
    graph_lib
)

gtest_discover_tests(test_${PROJECT_NAME})
