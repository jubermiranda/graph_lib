#pragma once

#include "graph.h"
#include <ostream>

namespace graph_lib {

class AdjacencyMtr {
public:
  ~AdjacencyMtr();
  AdjacencyMtr() : m_graph(nullptr) {};
  AdjacencyMtr(const GraphBase *graph);

  void change_graph(const GraphBase *graph);

  friend std::ostream& operator<<(std::ostream &os, const AdjacencyMtr &adjMtr);

private:
  const GraphBase *m_graph;
  int **m_matrix;
  void clear();
  void init_directed_mtr();
  void init_nondirected_mtr();
  void load_graph();
};

}
