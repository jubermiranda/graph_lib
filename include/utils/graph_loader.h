#pragma once

#include <cstddef>
#include <fstream>
#include <istream>
#include <memory>
#include <string>
#include <vector>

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

  Graph *graph();

private:
  Graph *m_graph;

  //

  void clear();

  void load_header(
      std::istream &in,
      size_t* vertice_len,
      size_t* edge_len,
      bool* is_directed
  );

  std::vector<Vertice*> make_vertices(
      std::istream &in,
      size_t vertice_amount
  );

  std::vector<Edge*> make_edges(
      std::istream &in,
      size_t edges_amount,
      std::vector<Vertice*>& vertices,
      bool is_directed
  );

  Vertice *create_vertice(std::string);
  Edge create_edge();
};

};
