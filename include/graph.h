#pragma once

#include <cstddef>
#include <string>
#include <ostream>
#include <vector>

#include "components/edge.h"
#include "components/vertice.h"

namespace graph_lib {

typedef struct {
  bool isDirected;
  bool isWeighted;
} GrapgCreateInfo;

typedef struct {
  std::string name;
  void *data;
} GraphData;


class GraphBase {
public:
  virtual ~GraphBase();

  virtual void add_vertice(const GraphData &data);
  virtual void add_edge(
      std::string v1,
      std::string v2,
      en_GraphDirection direction
  ) = 0;
  virtual bool is_directed() const = 0;
  virtual bool v1_conn_v2(size_t v1_pos, size_t v2_pos) const = 0;

  // Stream support: base declares the contract; derived classes implement.
  virtual void print_vertices(std::ostream &os) const = 0;
  virtual void print_edges(std::ostream &os) const = 0;
  friend std::ostream& operator<<(std::ostream &os, const GraphBase &g);

  Vertice *find_vertice(std::string name);
  int vertice_pos(const Vertice *vert) const;

  std::vector<Vertice*> vertices;
  std::vector<Edge *> edges;
  bool m_has_self_loop = false;
  bool m_has_paralel_edges = false;
};


class GraphNoDir : public GraphBase {
public:
  GraphNoDir(const GraphNoDir &other) = delete;
  GraphNoDir() : GraphNoDir({
      false,
      false
  }) {}
  ~GraphNoDir() = default;

  void add_edge(
      std::string v1,
      std::string v2,
      en_GraphDirection direction = en_GraphDirection::UNDIRECTED
  ) override;
  bool is_directed() const override { return false; }
  bool v1_conn_v2(size_t v1_pos, size_t v2_pos) const override;
  void print_vertices(std::ostream &os) const override;
  void print_edges(std::ostream &os) const override;

private:
  GraphNoDir(const GrapgCreateInfo &info);
};

class GraphDir : public GraphBase {
public:
  ~GraphDir() = default;
  GraphDir(const GraphDir &other) = delete;
  GraphDir() : GraphDir({
      true,
      false
  }) {}

  void add_edge(
      std::string v1,
      std::string v2,
      en_GraphDirection direction
  ) override;
  bool is_directed() const override { return true; }
  bool v1_conn_v2(size_t v1_pos, size_t v2_pos) const override;
  void print_vertices(std::ostream &os) const override;
  void print_edges(std::ostream &os) const override;

private:
  GraphDir(const GrapgCreateInfo &info);
};

}
