#pragma once

#include "graph.h"
namespace graph_lib {

class AdjacencyMtr {
public:
  ~AdjacencyMtr();
  AdjacencyMtr();
  AdjacencyMtr(const Graph &);
};

}
