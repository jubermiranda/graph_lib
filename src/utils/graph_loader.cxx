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

namespace graph_lib {

GraphLoader::~GraphLoader()
{
  this->clear();
}

GraphLoader::GraphLoader() : m_graph(nullptr) {}

GraphLoader::GraphLoader(const GraphLoader &other)
{
  *m_graph = *(other.m_graph);
}

GraphLoader::GraphLoader(std::string file_path)
{
  reload_from_file(file_path);
}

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

    auto vertices = make_vertices(
        file,
        vertice_len
    );
    auto edges = make_edges(
        file,
        edge_len,
        vertices,
        is_directed
    );
    this->clear();
    this->m_graph = new Graph;
    this->m_graph->edges = edges;
    this->m_graph->vertices = vertices;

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

Graph *GraphLoader::graph()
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

std::vector<Vertice*> GraphLoader::make_vertices(
    std::istream &in,
    size_t vertice_amount
){
  std::vector<Vertice*> results;

  std::string v_name;
  for(int i = 0; i < vertice_amount; i++){
    in >> v_name;
    results.push_back(
      create_vertice(v_name)
    );
  }
  validate_end_line(in);

  return results;
}

std::vector<Edge*> GraphLoader::make_edges(
    std::istream &in,
    size_t edges_amount,
    std::vector<Vertice*>& vertices,
    bool is_directed
){
  std::vector<Edge*> results;

  std::string v1;
  std::string v2;
  std::string connection;

  for(int i = 0; i < edges_amount; i++){
    if(!(in >> v1 >> connection >> v2))
      throw std::runtime_error("invalid edge format");
    Vertice *v1_ptr = nullptr;
    Vertice *v2_ptr = nullptr;
    for(int i = 0; i < vertices.size(); i++){
      if(vertices[i]->name == v1)
        v1_ptr = vertices[i];
      if(vertices[i]->name == v2)
        v2_ptr = vertices[i];

      if(v1_ptr != nullptr && v2_ptr != nullptr)
        break;
    }
    if(v1_ptr == nullptr)
      throw std::runtime_error("unknow vertice: " + v1);
    if(v2_ptr == nullptr)
      throw std::runtime_error("unknow vertice: " + v2);

    if(is_directed){

      if(connection == "-"){
        Edge edg;
        edg.v1 = v1_ptr;
        edg.v2 = v2_ptr;
        results.push_back(new Edge(edg));
        continue;
      } else {
        throw std::runtime_error("invalid connection: " + connection);
      }

    } else {
      if(
          connection != "<-" &&
          connection != "->" &&
          connection != "<->"
      ) {
        throw std::runtime_error("invalid connection: " + connection);
      }

      EdgeDirect edg;
      edg.v1 = v1_ptr;
      edg.v2 = v2_ptr;

      if(connection[0] == '<'){
        edg.is_v1_to_v2 = true;
        results.push_back(new EdgeDirect(edg));
      }
      if (connection[connection.size()-1] == '>'){
        edg.is_v1_to_v2 = false;
        results.push_back(new EdgeDirect(edg));
      }
    }

    validate_end_line(in);
  }

  return results;
}

bool validate_end_line(std::istream &in)
{
  // windows
  if(in.peek() == '\r'){
    in.get();
  }

  return (in.peek() == '\n');
}

Vertice* GraphLoader::create_vertice(std::string name)
{
  return new Vertice {name};
}

void GraphLoader::clear()
{
  if(!(this->m_graph))
    return;

  for(auto v: this->m_graph->vertices){
    if(v)
      delete v;
  }
  for(auto e: this->m_graph->edges){
    if(e)
      delete e;
  }

  delete this->m_graph;
}

} // namespace graph_lib
