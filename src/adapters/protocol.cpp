#include "adapters/protocol.hpp"

#include <sstream>

static std::string joinRoute(const Route &route) {
  std::string text;
  for (size_t i = 0; i < route.size(); i++) {
    if (i > 0)
      text += " ";
    text += std::to_string(route[i]);
  }
  return text;
}

static Route splitRoute(const std::string &text) {
  Route route;
  std::istringstream words(text);
  int hop;
  while (words >> hop)
    route.push_back(hop);
  return route;
}

static std::string joinPositions(const std::vector<size_t> &positions) {
  std::string text;
  for (size_t i = 0; i < positions.size(); i++) {
    if (i > 0)
      text += ";";
    text += std::to_string(positions[i]);
  }
  return text;
}

static std::vector<size_t> splitPositions(const std::string &text) {
  std::vector<size_t> positions;
  std::istringstream items(text);
  std::string item;
  while (std::getline(items, item, ';'))
    positions.push_back(std::stoul(item));
  return positions;
}

std::string encodeRequest(const Request &request) {
  return std::to_string((int)request.command) + "\n" +
         joinRoute(request.route) + "\n" + std::to_string(request.childId) +
         "\n" + request.text + "\n" + request.pattern;
}

bool decodeRequest(const std::string &payload, Request &request) {
  std::istringstream lines(payload);
  std::string command, route, childId;
  if (!std::getline(lines, command) || !std::getline(lines, route) ||
      !std::getline(lines, childId) || !std::getline(lines, request.text))
    return false;
  std::getline(lines, request.pattern, '\0');

  int number = std::atoi(command.c_str());
  if (number < (int)Command::Ping || number > (int)Command::Search)
    return false;
  request.command = (Command)number;
  request.route = splitRoute(route);
  request.childId = std::atoi(childId.c_str());
  return true;
}

std::string encodeResult(const Result &result) {
  return std::to_string((int)result.status) + "\n" +
         std::to_string(result.pid) + "\n" + joinPositions(result.positions) +
         "\n" + result.reason;
}

Result decodeResult(const std::string &payload) {
  std::istringstream lines(payload);
  std::string status, pid, positions;
  std::getline(lines, status);
  std::getline(lines, pid);
  std::getline(lines, positions);

  Result result;
  result.status = (Status)std::atoi(status.c_str());
  result.pid = std::atoi(pid.c_str());
  result.positions = splitPositions(positions);
  std::getline(lines, result.reason, '\0');
  return result;
}
