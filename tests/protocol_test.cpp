#include <gtest/gtest.h>

#include "adapters/protocol.hpp"

TEST(Protocol, RequestRoundTrip) {
  Request request;
  request.command = Command::Search;
  request.route = {20, 40};
  request.text = "a b c";
  request.pattern = "b";

  Request decoded;
  ASSERT_TRUE(decodeRequest(encodeRequest(request), decoded));
  EXPECT_EQ(decoded.command, Command::Search);
  EXPECT_EQ(decoded.route, Route({20, 40}));
  EXPECT_EQ(decoded.text, "a b c");
  EXPECT_EQ(decoded.pattern, "b");
}

TEST(Protocol, ResultRoundTrip) {
  Result result;
  result.positions = {0, 7};
  EXPECT_EQ(decodeResult(encodeResult(result)).positions,
            std::vector<size_t>({0, 7}));

  Result error = decodeResult(encodeResult(errorResult(Status::Failed, "x")));
  EXPECT_EQ(error.status, Status::Failed);
  EXPECT_EQ(error.reason, "x");
}

TEST(Protocol, RejectsGarbage) {
  Request request;
  EXPECT_FALSE(decodeRequest("", request));
  EXPECT_FALSE(decodeRequest("9\n\n0\n\n", request));
}
