#include "graph.h"
#include "components/edge.h"
#include "components/vertice.h"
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


} // namespace graph_lib
