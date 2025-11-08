cmake_minimum_required(VERSION 3.14)
project(graph)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(${PROJECT_NAME}_lib
  src/components/edge.cxx
  src/components/vertice.cxx
  src/components/matrix_adjacency.cxx
  src/components/matrix_incidence.cxx
  src/utils/graph_loader.cxx
  src/graph.cxx
)

target_include_directories(${PROJECT_NAME}_lib
  PUBLIC
    include/
)

# CLI executable
add_executable(${PROJECT_NAME}
  src/main.cxx
)

target_link_libraries(${PROJECT_NAME}
  PRIVATE
    ${PROJECT_NAME}_lib
)

option(BUILD_TESTS "Build project tests" ON)
if(BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
