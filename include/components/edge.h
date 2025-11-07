#pragma once

# include "vertice.h"

namespace graph_lib {

class Edge {
public:
  virtual ~Edge(){}

  Vertice* v1;
  Vertice* v2;
};

class EdgeDirect : public Edge {
public:
  virtual ~EdgeDirect(){}
  bool is_v1_to_v2;
};

}
