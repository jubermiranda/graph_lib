#include "components/matrix_adjacency.h"
#include <gtest/gtest.h>

#include <filesystem>
#include <sstream>
#include "utils/graph_loader.h"

using std::string;

namespace {
namespace fs = std::filesystem;

const fs::path test_data_dir =
    fs::path(__FILE__).parent_path().parent_path() / "data";

const string valid_directed_file_in =
    (test_data_dir / "valid_input_graph_directed.txt").string();
const string valid_undirected_file_in =
    (test_data_dir / "valid_input_graph_undirected.txt").string();
const string heavy_directed_file_in =
    (test_data_dir / "heavy_valid_input_graph_directed.txt").string();
const string heavy_undirected_file_in =
    (test_data_dir / "heavy_valid_input_graph_undirected.txt").string();
} // namespace

class AdjacencyMtrTestFixture : public ::testing::Test {
protected:
  void SetUp() override {}
  void TearDown() override {}

  graph_lib::GraphLoader loader;
};

TEST_F(AdjacencyMtrTestFixture, OperatorOutWorksForDirectedGraphs) {
  ASSERT_NO_THROW(loader.reload_from_file(valid_directed_file_in));
  graph_lib::AdjacencyMtr adjacency(loader.graph());

  std::ostringstream stream;
  stream << adjacency;

  const std::string expected =
      "Adjacency Matrix: \n"
      "[0][1][0]\n"
      "[0][0][1]\n"
      "[1][0][0]\n"
      "---------\n";

  EXPECT_EQ(expected, stream.str());
}


TEST_F(AdjacencyMtrTestFixture, OperatorOutWorksForNonDirectedGraphs) {
  ASSERT_NO_THROW(loader.reload_from_file(valid_undirected_file_in));
  graph_lib::AdjacencyMtr adjacency(loader.graph());

  std::ostringstream stream;
  stream << adjacency;

  const std::string expected =
      "Adjacency Matrix: \n"
      "[0][1][0][1]\n"
      "[1][0][1][0]\n"
      "[0][1][0][0]\n"
      "[1][0][0][0]\n"
      "---------\n";

  EXPECT_EQ(expected, stream.str());
}

TEST_F(AdjacencyMtrTestFixture, OperatorOutWorksForDirectedGraphsWithHeavyInput) {
  ASSERT_NO_THROW(loader.reload_from_file(heavy_directed_file_in));
  graph_lib::AdjacencyMtr adjacency(loader.graph());

  std::ostringstream stream;
  stream << adjacency;

  const std::string expected =
      "Adjacency Matrix: \n"
      "[0][1][1][1][1]\n"
      "[0][0][0][1][0]\n"
      "[1][1][0][0][1]\n"
      "[0][0][1][0][0]\n"
      "[1][0][0][1][0]\n"
      "---------\n";

  EXPECT_EQ(expected, stream.str());
}

TEST_F(AdjacencyMtrTestFixture, OperatorOutWorksForNonDirectedGraphsWithHeavyInput) {
  ASSERT_NO_THROW(loader.reload_from_file(heavy_undirected_file_in));
  graph_lib::AdjacencyMtr adjacency(loader.graph());

  std::ostringstream stream;
  stream << adjacency;

  const std::string expected =
      "Adjacency Matrix: \n"
      "[0][1][1][0][0][0]\n"
      "[1][0][0][1][0][1]\n"
      "[1][0][0][1][1][0]\n"
      "[0][1][1][0][0][1]\n"
      "[0][0][1][0][0][1]\n"
      "[0][1][0][1][1][0]\n"
      "---------\n";

  EXPECT_EQ(expected, stream.str());
}
