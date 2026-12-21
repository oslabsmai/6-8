#include "domain/tree.hpp"

#include <algorithm>

bool Tree::contains(int id) const { return nodes_.count(id) > 0; }

void Tree::add(int id, int parent, int pid) { nodes_[id] = Node{parent, pid}; }

Route Tree::routeTo(int id) const {
  Route route;
  while (contains(id)) {
    route.push_back(id);
    id = nodes_.at(id).parent;
  }
  std::reverse(route.begin(), route.end());
  return route;
}

std::vector<int> Tree::rootPids() const {
  std::vector<int> pids;
  for (const auto &item : nodes_)
    if (item.second.parent == kNoParent)
      pids.push_back(item.second.pid);
  return pids;
}
