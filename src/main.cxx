#include <iostream>
#include <string>

#include "components/matrix_adjacency.h"
#include "components/matrix_incidence.h"
#include "utils/graph_loader.h"

int main(int argc, char** argv)
{
  using namespace graph_lib;

  if(argc != 2){
    std::cerr << "Usage: " << argv[0] << " <graph_file>" << std::endl;
    return 1;
  }

  const std::string file_path = argv[1];

  try {
    GraphLoader loader(file_path);

    GraphBase* g = loader.graph();
    if(!g){
      std::cerr << "Error: no graph loaded" << std::endl;
      return 1;
    }

    std::cout << "Graph:" << std::endl;
    std::cout << "<not impl>" << std::endl;
    std::cout << "---------" << std::endl;

    AdjacencyMtr adj(g);
    std::cout << adj;

    IncidenceMtr inc(g);
    std::cout << inc;

  } catch(const std::exception &e){
    std::cerr << "Error: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}

