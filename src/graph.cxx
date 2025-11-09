#include "graph.h"
#include "components/edge.h"
#include "components/vertice.h"
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <sstream>
#include <vector>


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

std::ostream& operator<<(std::ostream &os, const GraphBase &g)
{
  os << "Graph -----" << std::endl;
  os << "type: " << (g.is_directed() ? "directed" : "undirected") << std::endl;
  os << "total vertices: " << g.vertices.size() << std::endl;
  os << "total edges: " << g.edges.size() << std::endl;
  os << "is_simple: "
     << ((g.m_has_self_loop || g.m_has_paralel_edges) ? "no" : "yes")
     << std::endl;
  os << "has_self_loop: " << (g.m_has_self_loop ? "yes" : "no") << std::endl;
  os << "has_paralel_edges: " << (g.m_has_paralel_edges ? "yes" : "no") << std::endl;

  // degree sequence
  if(g.is_directed()){
    std::vector<int> out_deg(g.vertices.size(), 0);
    std::vector<int> in_deg(g.vertices.size(), 0);
    for(auto edge_ptr : g.edges){
      auto *e = dynamic_cast<EdgeDirect*>(edge_ptr);
      if(!e) continue;
      int src = g.vertice_pos(e->m_v1);
      int dst = g.vertice_pos(e->m_v2);
      if(e->m_direction == en_GraphDirection::V1_TO_V2){
        if(src >= 0) out_deg[src] += 1;
        if(dst >= 0) in_deg[dst] += 1;
      } else { // V2_TO_V1
        if(dst >= 0) out_deg[dst] += 1;
        if(src >= 0) in_deg[src] += 1;
      }
    }
    os << "degree sequence: [";
    for(size_t i = 0; i < out_deg.size(); ++i){
      if(i > 0) os << ", ";
      os << "{ " << g.vertices[i]->name << ": { in: "
         << in_deg[i] << ", out: " << out_deg[i] << " } }";
    }
    os << "]" << std::endl;
  } else {
    std::vector<int> degree_seq(g.vertices.size(), 0);
    for(auto e : g.edges){
      int a = g.vertice_pos(e->m_v1);
      int b = g.vertice_pos(e->m_v2);
      if(a >= 0) degree_seq[a] += 1;
      if(b >= 0) degree_seq[b] += 1;
    }
    os << "degree sequence: [";
    for(size_t i = 0; i < degree_seq.size(); ++i){
      if(i > 0) os << ", ";
      os << g.vertices[i]->name << ": " << degree_seq[i];
    }
    os << "]" << std::endl;
  }
  os << "-------" << std::endl;

  os << "vertices: ";
  g.print_vertices(os);
  os << std::endl;

  os << "edges: ";
  g.print_edges(os);
  os << std::endl;

  os << "------" << std::endl;

  return os;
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

    // flags: self-loop and parallel edges (undirected)
    if(vert1 == vert2)
      this->m_has_self_loop = true;

    for(auto e : this->edges){
      if(
          (e->m_v1 == vert1 && e->m_v2 == vert2) ||
          (e->m_v1 == vert2 && e->m_v2 == vert1)
      ){
        this->m_has_paralel_edges = true;
        break;
      }
    }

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

// Print vertices (undirected): [a, b, c]
void GraphNoDir::print_vertices(std::ostream &os) const
{
  std::ostringstream out;
  size_t n = this->vertices.size();
  out << "[";
  for(size_t i = 0; i < n; ++i){
    if(i > 0) out << ", ";
    out << this->vertices[i]->name;
  }
  out << "]";
  os << out.str();
}

// Print edges (undirected) as adjacency list per vertex
void GraphNoDir::print_edges(std::ostream &os) const
{
  std::ostringstream out;
  size_t n = this->vertices.size();
  out << "{\n\t";
  for(size_t i = 0; i < n; ++i){
    if(i > 0) out << ", ";
    out << "{ " << this->vertices[i]->name << "->[";
    bool firstNeighbor = true;
    for(size_t j = 0; j < n; ++j){
      if(this->v1_conn_v2(i, j)){
        if(!firstNeighbor) out << ", ";
        firstNeighbor = false;
        out << this->vertices[j]->name;
      }
    }
    out << "] }";
  }
  out << "\n}";
  os << out.str();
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

    // flags: self-loop and parallel edges (directed, orientation matters)
    if(vert1 == vert2)
      this->m_has_self_loop = true;

    for(auto edge_ptr : this->edges){
      auto *e = dynamic_cast<EdgeDirect*>(edge_ptr);
      if(!e) continue;
      if(direction == en_GraphDirection::V1_TO_V2){
        if(e->m_v1 == vert1 && e->m_v2 == vert2 && e->m_direction == en_GraphDirection::V1_TO_V2){
          this->m_has_paralel_edges = true;
          break;
        }
      } else { // V2_TO_V1
        if(e->m_v1 == vert2 && e->m_v2 == vert1 && e->m_direction == en_GraphDirection::V2_TO_V1){
          this->m_has_paralel_edges = true;
          break;
        }
      }
    }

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

// Print vertices (directed): [a, b, c]
void GraphDir::print_vertices(std::ostream &os) const
{
  std::ostringstream out;
  size_t n = this->vertices.size();
  out << "[";
  for(size_t i = 0; i < n; ++i){
    if(i > 0) out << ", ";
    out << this->vertices[i]->name;
  }
  out << "]";
  os << out.str();
}

// Print edges (directed) as adjacency list per vertex (out-neighbors)
void GraphDir::print_edges(std::ostream &os) const
{
  std::ostringstream out;
  size_t n = this->vertices.size();
  out << "{\n\t";
  for(size_t i = 0; i < n; ++i){
    if(i > 0) out << ", ";
    out << "{ " << this->vertices[i]->name << "->[";
    bool firstNeighbor = true;
    for(auto edge_ptr : this->edges){
      auto *e = dynamic_cast<EdgeDirect*>(edge_ptr);
      if(!e) continue;
      if(e->m_direction == en_GraphDirection::V1_TO_V2 && e->m_v1 == this->vertices[i]){
        if(!firstNeighbor) out << ", ";
        firstNeighbor = false;
        out << e->m_v2->name;
      }
      if(e->m_direction == en_GraphDirection::V2_TO_V1 && e->m_v2 == this->vertices[i]){
        if(!firstNeighbor) out << ", ";
        firstNeighbor = false;
        out << e->m_v1->name;
      }
    }
    out << "] }";
  }
  out << "\n}";
  os << out.str();
}


} // namespace graph_lib
