#include "utils/graph_loader.h"
#include "components/vertice.h"

#include <cstddef>
#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace graph_lib {

GraphLoader::~GraphLoader(){}

GraphLoader::GraphLoader() : m_graph(nullptr) {}

GraphLoader::GraphLoader(const GraphLoader &other)
{
  *m_graph = *(other.m_graph);
}

GraphLoader::GraphLoader(std::string file_path)
{
  reload_from_file(file_path);
}

void GraphLoader::reload_from_file(std::string file_path)
{
  size_t vertice_len;
  size_t edge_len;
  bool is_directed;

  std::ifstream file(file_path);
  if(!file.is_open()){
    throw std::runtime_error("error opening file");
  }

  try {

    load_header(
        file,
        &vertice_len,
        &edge_len,
        &is_directed
    );

    auto vertives = make_vertices(
        file,
        vertice_len
    );
    auto edges = make_edges(
        file,
        edge_len
    );

  } catch (std::runtime_error &e){
    std::cerr << "error loading items: " << e.what() << std::endl;
  }
}

void GraphLoader::reload_from_stdin()
{
  throw std::runtime_error("not impl");
}

Graph GraphLoader::graph() const
{
  throw std::runtime_error("not impl");
}

} // namespace graph_lib
