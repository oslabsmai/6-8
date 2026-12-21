#include "domain/search.hpp"

std::vector<size_t> findAll(const std::string &text,
                            const std::string &pattern) {
  std::vector<size_t> positions;
  size_t match = text.find(pattern);
  while (match != std::string::npos) {
    positions.push_back(match);
    match = text.find(pattern, match + 1);
  }
  return positions;
}
