#pragma once

#include <map>
#include <vector>

#include "domain/request.hpp"

const int kNoParent = -1;

class Tree {
 public:
  bool contains(int id) const;
  void add(int id, int parent, int pid);
  Route routeTo(int id) const;
  std::vector<int> rootPids() const;

 private:
  struct Node {
    int parent;
    int pid;
  };

  std::map<int, Node> nodes_;
};
