#pragma once

#include "graph.h"
#include <ostream>

namespace graph_lib {

class IncidenceMtr {
public:
  ~IncidenceMtr();
  IncidenceMtr();
  explicit IncidenceMtr(const GraphBase *graph);

  void change_graph(const GraphBase *graph);

  friend std::ostream& operator<<(std::ostream &os, const IncidenceMtr &incMtr);

private:
  const GraphBase *m_graph;
  int **m_matrix;

  void clear();
  void load_graph();
  void init_matrix();
};

}
