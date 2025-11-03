#pragma once

#include <string>

#include "graph.h"

namespace graph_lib {

class GraphLoader {
public:
  ~GraphLoader();
  GraphLoader();
  GraphLoader(const GraphLoader&);
  GraphLoader(std::string file_path);

  void reload_from_file(std::string file_path);
  void reload_from_stdin();

  Graph graph() const;

private:
  Graph *m_graph;
};

};
