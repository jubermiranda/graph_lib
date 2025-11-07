#pragma once

#include <vector>

#include "components/edge.h"
#include "components/vertice.h"

namespace graph_lib {

class Graph {
public:
  std::vector<Vertice*> vertices;
  std::vector<Edge *> edges;
};

}
