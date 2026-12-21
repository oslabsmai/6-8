#include "adapters/console.hpp"

#include <sstream>

static std::string formatPositions(const std::vector<size_t> &positions) {
  if (positions.empty())
    return "-1";
  std::string text;
  for (size_t i = 0; i < positions.size(); i++) {
    if (i > 0)
      text += ";";
    text += std::to_string(positions[i]);
  }
  return text;
}

Console::Console(ClusterService &cluster, std::istream &in, std::ostream &out)
    : cluster_(cluster), in_(in), out_(out) {}

void Console::run() {
  std::string line;
  while (std::getline(in_, line) && runLine(line)) {
  }
  for (std::thread &thread : execThreads_)
    thread.join();
}

bool Console::runLine(const std::string &line) {
  std::istringstream words(line);
  std::string name;
  if (!(words >> name))
    return true;

  std::vector<int> numbers;
  int number;
  while (words >> number)
    numbers.push_back(number);
  bool clean = words.eof();

  if (clean && name == "exit" && numbers.empty())
    return false;
  if (clean && name == "create" && numbers.size() == 1)
    create(numbers[0], kNoParent);
  else if (clean && name == "create" && numbers.size() == 2)
    create(numbers[0], numbers[1]);
  else if (clean && name == "ping" && numbers.size() == 1)
    ping(numbers[0]);
  else if (clean && name == "exec" && numbers.size() == 1)
    exec(numbers[0]);
  else
    print("Error: Unknown command");
  return true;
}

void Console::create(int id, int parent) {
  Result result = cluster_.create(id, parent);
  switch (result.status) {
  case Status::Ok:
    print("Ok: " + std::to_string(result.pid));
    break;
  case Status::AlreadyExists:
    print("Error: Already exists");
    break;
  case Status::NotFound:
    print("Error: Parent not found");
    break;
  case Status::Unavailable:
    print("Error: Parent is unavailable");
    break;
  default:
    print("Error: " + result.reason);
    break;
  }
}

void Console::ping(int id) {
  Result result = cluster_.ping(id);
  if (result.status == Status::Ok)
    print("Ok: 1");
  else if (result.status == Status::NotFound)
    print("Error: Not found");
  else
    print("Ok: 0");
}

void Console::exec(int id) {
  std::string prefix = ":" + std::to_string(id) + ": ";
  std::string text, pattern;
  if (!std::getline(in_, text) || !std::getline(in_, pattern)) {
    print("Error" + prefix + "Expected text and pattern");
    return;
  }

  execThreads_.emplace_back([this, id, prefix, text, pattern] {
    Result result = cluster_.search(id, text, pattern);
    if (result.status == Status::Ok)
      print("Ok" + prefix + formatPositions(result.positions));
    else if (result.status == Status::NotFound)
      print("Error" + prefix + "Not found");
    else if (result.status == Status::Unavailable)
      print("Error" + prefix + "Node is unavailable");
    else
      print("Error" + prefix + result.reason);
  });
}

void Console::print(const std::string &line) {
  std::lock_guard<std::mutex> lock(outMutex_);
  out_ << line << std::endl;
}
