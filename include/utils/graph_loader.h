#pragma once

#include <cstddef>
#include <istream>
#include <string>

#include "graph.h"

namespace graph_lib {

class GraphLoader {
public:
  ~GraphLoader();
  GraphLoader();
  GraphLoader(const GraphLoader&) = delete;
  GraphLoader(std::string file_path);

  void reload_from_file(std::string file_path);
  void reload_from_stdin();

  GraphBase *graph();

private:
  GraphBase *m_graph;

  //

  void clear();

  void load_header(
      std::istream &in,
      size_t* vertice_len,
      size_t* edge_len,
      bool* is_directed
  );

  void make_vertices(
      std::istream &in,
      size_t vertice_amount
  );

  void make_edges(
      std::istream &in,
      size_t edges_amount
  );

  void validate_connection(std::string con);
};

};
