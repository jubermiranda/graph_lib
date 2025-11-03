#include "utils/graph_loader.h"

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
