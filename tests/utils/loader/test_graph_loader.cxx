#include "utils/graph_loader.h"
#include <gtest/gtest.h>
#include <filesystem>
#include <vector>

using std::string;

namespace {
namespace fs = std::filesystem;

const fs::path test_data_dir =
    fs::path(__FILE__).parent_path().parent_path().parent_path() / "data";

const string valid_directed_file_in =
    (test_data_dir / "valid_input_graph_directed.txt").string();
const string valid_undirected_file_in =
    (test_data_dir / "valid_input_graph_undirected.txt").string();
} // namespace

class GraphLoaderTestFixture : public ::testing::Test {
protected:
  void SetUp() override {
    loader_directed.reload_from_file(valid_directed_file_in);
    loader_undirected.reload_from_file(valid_undirected_file_in);
  }

  void TearDown() override {}

  graph_lib::GraphLoader loader_directed;
  graph_lib::GraphLoader loader_undirected;
};

TEST_F(GraphLoaderTestFixture, DirectedLoadWorks) {
  auto *graph = loader_directed.graph();
  ASSERT_NE(graph, nullptr);
  ASSERT_EQ(graph->vertices.size(), 3u);
  ASSERT_EQ(graph->edges.size(), 3u);

  EXPECT_EQ(graph->vertices[0]->name, "s");
  EXPECT_EQ(graph->vertices[1]->name, "t");
  EXPECT_EQ(graph->vertices[2]->name, "u");

  const std::vector<std::pair<string, string>> expected_edges = {
      {"s", "t"},
      {"t", "u"},
      {"u", "s"},
  };

  for (size_t i = 0; i < expected_edges.size(); ++i) {
    auto *edge = graph->edges[i];
    ASSERT_NE(edge, nullptr);
    EXPECT_EQ(edge->v1->name, expected_edges[i].first);
    EXPECT_EQ(edge->v2->name, expected_edges[i].second);
    EXPECT_EQ(dynamic_cast<graph_lib::EdgeDirect *>(edge), nullptr);
  }
}

TEST_F(GraphLoaderTestFixture, UndirectedLoadWorks) {
  auto *graph = loader_undirected.graph();
  ASSERT_NE(graph, nullptr);
  ASSERT_EQ(graph->vertices.size(), 4u);
  ASSERT_EQ(graph->edges.size(), 4u);

  const std::vector<string> expected_vertices = {"a", "b", "c", "d"};
  for (size_t i = 0; i < expected_vertices.size(); ++i) {
    ASSERT_NE(graph->vertices[i], nullptr);
    EXPECT_EQ(graph->vertices[i]->name, expected_vertices[i]);
  }

  struct EdgeExpectation {
    string v1;
    string v2;
    bool is_v1_to_v2;
  };

  const std::vector<EdgeExpectation> expected_edges = {
      {"a", "b", true},  // b -> a due to leading '<'
      {"a", "b", false}, // a -> b due to trailing '>'
      {"b", "c", false},
      {"d", "a", true},
  };

  for (size_t i = 0; i < expected_edges.size(); ++i) {
    auto *edge = graph->edges[i];
    auto *directional_edge = dynamic_cast<graph_lib::EdgeDirect *>(edge);
    ASSERT_NE(directional_edge, nullptr);

    EXPECT_EQ(directional_edge->v1->name, expected_edges[i].v1);
    EXPECT_EQ(directional_edge->v2->name, expected_edges[i].v2);
    EXPECT_EQ(directional_edge->is_v1_to_v2, expected_edges[i].is_v1_to_v2);
  }
}
