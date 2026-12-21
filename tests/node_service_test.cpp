#include <gtest/gtest.h>

#include "fakes.hpp"
#include "usecases/node_service.hpp"

static Request searchRequest(const std::string &text,
                             const std::string &pattern) {
  Request request;
  request.command = Command::Search;
  request.text = text;
  request.pattern = pattern;
  return request;
}

TEST(NodeService, ForwardsWhenRouteIsNotOver) {
  FakeStarter starter;
  NodeService node(starter);
  FakeResponder responder;
  Request request;
  request.route = {20, 40};

  node.handle(request, responder);
  EXPECT_TRUE(responder.forwarded);
  EXPECT_EQ(responder.forwardedRoute, Route({20, 40}));
  EXPECT_FALSE(responder.replied);
}

TEST(NodeService, SearchesText) {
  FakeStarter starter;
  NodeService node(starter);

  FakeResponder found;
  node.handle(searchRequest("abracadabra", "abra"), found);
  EXPECT_EQ(found.reply_.positions, std::vector<size_t>({0, 7}));

  FakeResponder empty;
  node.handle(searchRequest("abc", ""), empty);
  EXPECT_EQ(empty.reply_.status, Status::InvalidInput);
  EXPECT_EQ(empty.reply_.reason, "Empty pattern");
}

TEST(NodeService, CreatesChild) {
  FakeStarter starter;
  NodeService node(starter);
  FakeResponder responder;
  Request request;
  request.command = Command::Create;
  request.childId = 70;

  node.handle(request, responder);
  EXPECT_EQ(responder.reply_.pid, 170);
  EXPECT_EQ(starter.started, std::vector<int>({70}));
}
