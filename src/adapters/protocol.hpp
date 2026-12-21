#pragma once

#include <string>

#include "domain/request.hpp"
#include "domain/result.hpp"

std::string encodeRequest(const Request &request);
bool decodeRequest(const std::string &payload, Request &request);

std::string encodeResult(const Result &result);
Result decodeResult(const std::string &payload);
