#include "utils/graph_loader.h"

#include <cstddef>
#include <fstream>
#include <iostream>
#include <istream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "components/edge.h"
#include "components/vertice.h"
#include "graph.h"

namespace graph_lib {

GraphLoader::~GraphLoader()
{
  this->clear();
}

GraphLoader::GraphLoader() : m_graph(nullptr) {}

GraphLoader::GraphLoader(std::string file_path)
  : m_graph(nullptr)
{
  reload_from_file(file_path);
}

// TODO: make load in a copy graph, and in the end set it
// so in case of error, dont change crr state of m_graph
void GraphLoader::reload_from_file(std::string file_path)
{
  size_t vertice_len;
  size_t edge_len;
  bool is_directed;

  std::ifstream file(file_path);
  if(!file.is_open()){
    throw std::runtime_error("error opening file");
  }

  try {
    load_header(
        file,
        &vertice_len,
        &edge_len,
        &is_directed
    );

    this->clear();
    if(is_directed)
      this->m_graph = new GraphDir();
    else
      this->m_graph = new GraphNoDir();

    make_vertices(
        file,
        vertice_len
    );
    make_edges(
        file,
        edge_len
    );

  } catch (std::runtime_error &e){
    std::cerr
      << "error loading items. cause: ["
      << e.what() <<"]"
      << std::endl;
  }
}

void GraphLoader::reload_from_stdin()
{
  throw std::runtime_error("not impl");
}

GraphBase *GraphLoader::graph()
{
  return this->m_graph;
}

// private

bool validate_end_line(std::istream &in);

void GraphLoader::load_header(
    std::istream &in,
    size_t* vertice_len,
    size_t* edge_len,
    bool* is_directed
){

// 10 11 0  # 10 vertices, 11 edges, undirected
  std::string line;
  if(!std::getline(in, line))
    throw std::runtime_error("invalid header format");

  std::istringstream iss(line);

  if(!(iss >> (*vertice_len) >> (*edge_len) >> (*is_directed))){
    throw std::runtime_error("invalid header values");
  }

  char extra;
  if(iss >> extra)
    throw std::runtime_error("extra values in header line");
}

void GraphLoader::make_vertices(
    std::istream &in,
    size_t vertice_amount
){
  std::string v_name;

  for(int i = 0; i < vertice_amount; i++){
    in >> v_name;
    this->m_graph->add_vertice({
        v_name, nullptr
    });
  }
  validate_end_line(in);
}

void GraphLoader::make_edges(
    std::istream &in,
    size_t edges_amount
){
  std::string v1;
  std::string v2;
  std::string connection;

  for(int i = 0; i < edges_amount; i++){
    if(!(in >> v1 >> connection >> v2))
      throw std::runtime_error("invalid edge format");

    try {
      validate_connection(connection);

      if(!(this->m_graph->is_directed())){
        // Non directed
        ((GraphNoDir*)this->m_graph)->add_edge(v1, v2);

      } else {
        // Directed
        if(connection[0] == '<'){
          en_GraphDirection direction = en_GraphDirection::V2_TO_V1;
          this->m_graph->add_edge(v1, v2, direction);
        }
        if (connection[connection.size()-1] == '>'){
          en_GraphDirection direction = en_GraphDirection::V1_TO_V2;
          this->m_graph->add_edge(v1, v2, direction);
        }
      }
    } catch (std::runtime_error &e){
      std::cerr << "[ERR loading edges]: " << e.what() << std::endl;
    }
    validate_end_line(in);
  }
}

void GraphLoader::clear(){
  if(this->m_graph)
    delete this->m_graph;
}

void GraphLoader::validate_connection(std::string con){
  if(this->m_graph->is_directed()){

    if(
        con != "<-" &&
        con != "->" &&
        con != "<->"
    ){
      throw std::runtime_error("invalid connection: " + con);
    }

  } else {

    if(con != "-"){
      throw std::runtime_error("invalid connection: " + con);
    }

  }
}


// local functions

bool validate_end_line(std::istream &in)
{
  // windows
  if(in.peek() == '\r'){
    in.get();
  }

  return (in.peek() == '\n');
}

} // namespace graph_lib

