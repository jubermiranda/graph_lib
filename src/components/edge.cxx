# include "components/edge.h"

namespace graph_lib {

EdgeDirect::EdgeDirect(
    Vertice *v1,
    Vertice *v2,
    en_GraphDirection direction
) : Edge(v1, v2), m_direction(direction) {}

EdgeDirect::EdgeDirect()
  : Edge(), m_direction(en_GraphDirection::V1_TO_V2) {}


EdgeDirect::EdgeDirect(const EdgeDirect &other)
  : Edge(other), m_direction(other.m_direction) {}

}
