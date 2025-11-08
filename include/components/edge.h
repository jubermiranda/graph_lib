#pragma once

# include "vertice.h"

namespace graph_lib {

enum class en_GraphDirection {
  UNDIRECTED,
  V1_TO_V2,
  V2_TO_V1
};

class Edge {
public:
  virtual ~Edge() = default;
  Edge(Vertice *v1, Vertice *v2) : m_v1(v1), m_v2(v2) {}
  Edge() : m_v1(nullptr), m_v2(nullptr){}

  Vertice* m_v1;
  Vertice* m_v2;
};

class EdgeDirect : public Edge {
public:
  ~EdgeDirect() = default;
  EdgeDirect();
  EdgeDirect(Vertice *v1, Vertice *v2, en_GraphDirection direction);
  EdgeDirect(const EdgeDirect &other);

  en_GraphDirection m_direction;
};

}
