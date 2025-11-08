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

TEST(GraphLoaderLoadTest, LoadNonDirected) {
  graph_lib::GraphLoader loader;
  ASSERT_NO_THROW(loader.reload_from_file(valid_undirected_file_in));

  auto *graph = loader.graph();
  ASSERT_NE(graph, nullptr);
  EXPECT_FALSE(graph->is_directed());

  const std::vector<string> expected_vertices = {"a", "b", "c", "d"};
  ASSERT_EQ(graph->vertices.size(), expected_vertices.size());
  for (size_t i = 0; i < expected_vertices.size(); ++i) {
    ASSERT_NE(graph->vertices[i], nullptr);
    EXPECT_EQ(graph->vertices[i]->name, expected_vertices[i]);
  }

  const std::vector<std::pair<string, string>> expected_edges = {
      {"a", "b"},
      {"b", "c"},
      {"d", "a"},
  };

  ASSERT_EQ(graph->edges.size(), expected_edges.size());
  for (size_t i = 0; i < expected_edges.size(); ++i) {
    auto *edge = graph->edges[i];
    ASSERT_NE(edge, nullptr);
    EXPECT_EQ(edge->m_v1->name, expected_edges[i].first);
    EXPECT_EQ(edge->m_v2->name, expected_edges[i].second);
  }
}

TEST(GraphLoaderLoadTest, LoadDirected) {
  graph_lib::GraphLoader loader;
  ASSERT_NO_THROW(loader.reload_from_file(valid_directed_file_in));

  auto *graph = loader.graph();
  ASSERT_NE(graph, nullptr);
  EXPECT_TRUE(graph->is_directed());

  const std::vector<string> expected_vertices = {"s", "t", "u"};
  ASSERT_EQ(graph->vertices.size(), expected_vertices.size());
  for (size_t i = 0; i < expected_vertices.size(); ++i) {
    ASSERT_NE(graph->vertices[i], nullptr);
    EXPECT_EQ(graph->vertices[i]->name, expected_vertices[i]);
  }

  struct EdgeExpectation {
    string from;
    string to;
    graph_lib::en_GraphDirection direction;
  };

  const std::vector<EdgeExpectation> expected_edges = {
      {"s", "t", graph_lib::en_GraphDirection::V1_TO_V2},
      {"t", "u", graph_lib::en_GraphDirection::V1_TO_V2},
      {"u", "s", graph_lib::en_GraphDirection::V1_TO_V2},
  };

  ASSERT_EQ(graph->edges.size(), expected_edges.size());
  for (size_t i = 0; i < expected_edges.size(); ++i) {
    auto *edge_direct = dynamic_cast<graph_lib::EdgeDirect *>(graph->edges[i]);
    ASSERT_NE(edge_direct, nullptr);

    EXPECT_EQ(edge_direct->m_v1->name, expected_edges[i].from);
    EXPECT_EQ(edge_direct->m_v2->name, expected_edges[i].to);
    EXPECT_EQ(edge_direct->m_direction, expected_edges[i].direction);
  }
}
