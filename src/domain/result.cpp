#include "domain/result.hpp"

Result okResult() { return Result(); }

Result errorResult(Status status, const std::string &reason) {
  Result result;
  result.status = status;
  result.reason = reason;
  return result;
}
