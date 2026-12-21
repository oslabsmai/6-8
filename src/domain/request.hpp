#pragma once

#include <string>
#include <vector>

using Route = std::vector<int>;

enum class Command { Ping, Create, Search };

struct Request {
  Command command = Command::Ping;
  Route route;
  int childId = 0;
  std::string text;
  std::string pattern;
};
