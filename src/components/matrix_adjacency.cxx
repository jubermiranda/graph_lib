#include "components/matrix_adjacency.h"
#include <cstddef>
#include <iterator>
#include <stdexcept>

namespace graph_lib {

AdjacencyMtr::AdjacencyMtr(const GraphBase *graph)
  : m_graph(graph){
  load_graph();
}

AdjacencyMtr::~AdjacencyMtr(){
  if(!m_matrix)
    return;
  this->clear();
}

void AdjacencyMtr::init_directed_mtr()
{
  int order = this->m_graph->vertices.size();

  this->m_matrix = new int*[order];

  for(int i = 0; i < order; i++){
    m_matrix[i] = new int[order];
    for(int j = 0; j < order; j++){
      m_matrix[i][j] = (int) m_graph->v1_conn_v2(i, j);
    }
  }
}

void AdjacencyMtr::init_nondirected_mtr(){
  int order = this->m_graph->vertices.size();

  this->m_matrix = new int*[order];

  for(int i = 0; i < order; i++){
    m_matrix[i] = new int[i+1];
    for(int j = 0; j <= i; j++){
      m_matrix[i][j] = (int) m_graph->v1_conn_v2(i, j);
    }
  }
}

void AdjacencyMtr::change_graph(const GraphBase *graph){
  this->clear();

  this->m_graph = graph;
  this->load_graph();
}

void AdjacencyMtr::load_graph(){
  if(!m_graph)
    return;

  if(m_graph->is_directed()){
    this->init_directed_mtr();
  } else {
    this->init_nondirected_mtr();
  }
}

void AdjacencyMtr::clear(){
  if(!(this->m_graph) && this->m_matrix)
    throw std::runtime_error("losg graph reference before clear matrix");
  if(!m_matrix)
    return;

  size_t order = this->m_graph->vertices.size();

  for(int i=0; i < order; i++){
    delete [] m_matrix[i];
  }
  delete [] m_matrix;

  m_matrix = nullptr;
  m_graph = nullptr;
}

std::ostream& operator<<(std::ostream &os, const AdjacencyMtr &adjMtr){
  if(!(adjMtr.m_graph))
    return os;

  size_t order = adjMtr.m_graph->vertices.size();

  os << "Adjacency Matrix: " << std::endl;

  if(adjMtr.m_graph->is_directed()){

    for(int i = 0; i < order; i++){
      for(int j = 0; j < order; j++){
        os << "[" << adjMtr.m_matrix[i][j] << "]";
      }
      os << std::endl;
    }

  } else {

    for(int i = 0; i < order; i++){
      int j = 0;
      while(j < order){
        if(j <= i){
          os << "[" << adjMtr.m_matrix[i][j] << "]";
        } else {
          os << "[" << adjMtr.m_matrix[j][i] << "]";
        }
        j++;
      }
      os << std::endl;
    }
  }

  os << "---------" << std::endl;

  return os;
}

}
