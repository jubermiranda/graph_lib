find_package(GTest REQUIRED)
include(GoogleTest)

add_executable(test_${PROJECT_NAME}
  utils/loader/test_graph_loader.cxx
  components/test_matrix_adjacency.cxx
  components/test_matrix_incidence.cxx
)

target_link_libraries(test_${PROJECT_NAME}
  PRIVATE
    GTest::gtest_main
    graph_lib
)

gtest_discover_tests(test_${PROJECT_NAME})
