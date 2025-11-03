#pragma once

#include <cstddef>
#include <fstream>
#include <memory>
#include <string>

#include "graph.h"
#include "components/vertice.h"
#include "components/edge.h"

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

  //

  void load_header(
      std::ifstream &file,
      size_t* vertice_len,
      size_t* edge_len,
      bool* is_directed
  );

  std::shared_ptr<Vertice> make_vertices(
      std::ifstream &file,
      size_t vertice_amount
  );

  std::shared_ptr<Edge> make_edges(
      std::ifstream &file,
      size_t edges_amount
  );
};

};
