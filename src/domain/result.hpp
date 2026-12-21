#pragma once

#include <string>
#include <vector>

enum class Status { Ok, InvalidInput, NotFound, AlreadyExists, Unavailable, Failed };

struct Result {
  Status status = Status::Ok;
  int pid = 0;
  std::vector<size_t> positions;
  std::string reason;
};

Result okResult();
Result errorResult(Status status, const std::string &reason = "");
