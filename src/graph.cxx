#include "graph.h"
#include "components/edge.h"
#include "components/vertice.h"
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>


namespace graph_lib {

GraphBase::~GraphBase()
{
  for(auto v : this->vertices){
    if(v)
      delete v;
  }
  for(auto e : this->edges){
    if(e)
      delete e;
  }
}

void GraphBase::add_vertice(const GraphData &data)
{
  this->vertices.push_back(
      new Vertice({
        data.name,
        data.data
      })
  );
}

Vertice *GraphBase::find_vertice(std::string name){
  for(auto v: this->vertices){
    if(v->name == name){
      return v;
    }
  }

  return nullptr;
}

int GraphBase::vertice_pos(const Vertice *vert) const{
  if(!vert)
    return -1;

  size_t order = this->vertices.size();
  for(size_t i = 0; i < order; ++i){
    if(this->vertices[i] == vert)
      return static_cast<int>(i);
  }
  return -1;
}

// Grapg non directed

void GraphNoDir::add_edge(
    std::string v1_name,
    std::string v2_name,
    en_GraphDirection direction
) {
  if(direction != en_GraphDirection::UNDIRECTED)
    throw std::runtime_error("GraphNoDir dont suport directions");

  try {
    Vertice *vert1 = find_vertice(v1_name);
    Vertice *vert2 = find_vertice(v2_name);

    this->edges.push_back(
        new Edge(vert1, vert2)
    );
  } catch (std::runtime_error &e){
    std::cerr << "[ERR]: " << e.what() << std::endl;
  }
}

GraphNoDir::GraphNoDir(const GrapgCreateInfo &info){
  // TODO: impl logic for weighted edges
}

bool GraphNoDir::v1_conn_v2(size_t v1_pos, size_t v2_pos) const{
  size_t edg_len = this->edges.size();
  for(auto e: this->edges){
    if(
        e->m_v1 == this->vertices[v1_pos] &&
        e->m_v2 == this->vertices[v2_pos]
    ) return true;
    if(
        e->m_v1 == this->vertices[v2_pos] &&
        e->m_v2 == this->vertices[v1_pos]
    ) return true;
  }

  return false;
}


// Grapg non directed


void GraphDir::add_edge(
    std::string v1_name,
    std::string v2_name,
    en_GraphDirection direction
) {
  if(direction == en_GraphDirection::UNDIRECTED)
    throw std::runtime_error("GraphDir expect a valid direction");

  try {
    Vertice *vert1 = find_vertice(v1_name);
    Vertice *vert2 = find_vertice(v2_name);

    this->edges.push_back(
        new EdgeDirect(vert1, vert2, direction)
    );
  } catch (std::runtime_error &e){
    std::cerr << "[ERR]: " << e.what() << std::endl;
  }
}

GraphDir::GraphDir(const GrapgCreateInfo &info){
  // TODO: impl logic for weighted edges
}

bool GraphDir::v1_conn_v2(size_t v1_pos, size_t v2_pos) const{
  for(auto edge_ptr : this->edges){
    auto *edge = dynamic_cast<EdgeDirect*>(edge_ptr);
    if(!edge)
      continue;

    const bool is_v1_to_v2 =
        edge->m_v1 == this->vertices[v1_pos] &&
        edge->m_v2 == this->vertices[v2_pos] &&
        edge->m_direction == en_GraphDirection::V1_TO_V2;

    const bool is_v2_to_v1 =
        edge->m_v1 == this->vertices[v2_pos] &&
        edge->m_v2 == this->vertices[v1_pos] &&
        edge->m_direction == en_GraphDirection::V2_TO_V1;

    if(is_v1_to_v2 || is_v2_to_v1)
      return true;
  }
  return false;
}


} // namespace graph_lib
