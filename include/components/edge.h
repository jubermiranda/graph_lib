#pragma once

# include "vertice.h"

namespace graph_lib {

class Edge {
public:
  Vertice* v1;
  Vertice* v2;
};

class EdgeDirect : public Edge {
public:
  bool direction;
};

}
