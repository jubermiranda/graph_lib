#include "components/matrix_incidence.h"

#include <cstddef>
#include <stdexcept>

#include "components/edge.h"

namespace graph_lib {

IncidenceMtr::IncidenceMtr()
  : m_graph(nullptr),
    m_matrix(nullptr) {}

IncidenceMtr::IncidenceMtr(const GraphBase *graph)
  : m_graph(graph),
    m_matrix(nullptr) {
  load_graph();
}

IncidenceMtr::~IncidenceMtr() {
  if(!m_matrix)
    return;
  clear();
}

void IncidenceMtr::change_graph(const GraphBase *graph){
  clear();
  m_graph = graph;
  load_graph();
}

void IncidenceMtr::load_graph(){
  if(!m_graph)
    return;
  init_matrix();
}

void IncidenceMtr::init_matrix(){
  size_t order = m_graph->vertices.size();
  size_t edge_len = m_graph->edges.size();

  m_matrix = new int*[order];

  for(size_t i = 0; i < order; ++i){
    m_matrix[i] = new int[edge_len];
    for(size_t j = 0; j < edge_len; ++j){
      m_matrix[i][j] = 0;
    }
  }

  for(size_t edge_pos = 0; edge_pos < edge_len; ++edge_pos){
    Edge *edge = m_graph->edges[edge_pos];
    if(!edge)
      continue;

    int v1_pos = m_graph->vertice_pos(edge->m_v1);
    int v2_pos = m_graph->vertice_pos(edge->m_v2);

    if(m_graph->is_directed()){
      auto *dir_edge = dynamic_cast<EdgeDirect*>(edge);
      if(!dir_edge)
        continue;

      if(dir_edge->m_direction == en_GraphDirection::V1_TO_V2){
        if(v1_pos >= 0)
          m_matrix[v1_pos][edge_pos] = 1;
        if(v2_pos >= 0)
          m_matrix[v2_pos][edge_pos] = -1;
      } else if(dir_edge->m_direction == en_GraphDirection::V2_TO_V1){
        if(v2_pos >= 0)
          m_matrix[v2_pos][edge_pos] = 1;
        if(v1_pos >= 0)
          m_matrix[v1_pos][edge_pos] = -1;
      }
    } else {
      if(v1_pos >= 0)
        m_matrix[v1_pos][edge_pos] = 1;
      if(v2_pos >= 0)
        m_matrix[v2_pos][edge_pos] = 1;
    }
  }
}

void IncidenceMtr::clear(){
  if(!(m_graph) && m_matrix)
    throw std::runtime_error("lost graph reference before clear matrix");
  if(!m_matrix)
    return;

  size_t order = m_graph->vertices.size();
  for(size_t i = 0; i < order; ++i){
    delete [] m_matrix[i];
  }
  delete [] m_matrix;

  m_matrix = nullptr;
  m_graph = nullptr;
}

std::ostream& operator<<(std::ostream &os, const IncidenceMtr &incMtr){
  if(!(incMtr.m_graph))
    return os;

  size_t order = incMtr.m_graph->vertices.size();
  size_t edge_len = incMtr.m_graph->edges.size();

  os << "Incidence Matrix: " << std::endl;
  for(size_t i = 0; i < order; ++i){
    for(size_t j = 0; j < edge_len; ++j){
      os << "[" << incMtr.m_matrix[i][j] << "]";
    }
    os << std::endl;
  }
  os << "---------" << std::endl;

  return os;
}

}
