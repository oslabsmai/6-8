#include <gtest/gtest.h>

#include "fakes.hpp"
#include "usecases/cluster_service.hpp"

TEST(ClusterService, CreatesRootsAndChildren) {
  FakeBroker broker;
  FakeStarter starter;
  ClusterService cluster(broker, starter);

  EXPECT_EQ(cluster.create(10, kNoParent).pid, 110);

  broker.answer.pid = 120;
  EXPECT_EQ(cluster.create(20, 10).pid, 120);
  EXPECT_EQ(broker.sent.back().command, Command::Create);
  EXPECT_EQ(broker.sent.back().route, Route({10}));
  EXPECT_EQ(broker.sent.back().childId, 20);

  broker.answer.pid = 140;
  cluster.create(40, 20);
  EXPECT_EQ(broker.sent.back().route, Route({10, 20}));
}

TEST(ClusterService, RejectsBadCreate) {
  FakeBroker broker;
  FakeStarter starter;
  ClusterService cluster(broker, starter);
  cluster.create(10, kNoParent);

  EXPECT_EQ(cluster.create(-5, kNoParent).status, Status::InvalidInput);
  EXPECT_EQ(cluster.create(10, kNoParent).status, Status::AlreadyExists);
  EXPECT_EQ(cluster.create(20, 99).status, Status::NotFound);

  starter.fails = true;
  EXPECT_EQ(cluster.create(30, kNoParent).status, Status::Failed);
}

TEST(ClusterService, FailedCreateDoesNotAddNode) {
  FakeBroker broker;
  FakeStarter starter;
  ClusterService cluster(broker, starter);
  cluster.create(10, kNoParent);

  broker.answer = errorResult(Status::Unavailable);
  EXPECT_EQ(cluster.create(20, 10).status, Status::Unavailable);
  EXPECT_EQ(cluster.ping(20).status, Status::NotFound);
}

TEST(ClusterService, SearchGoesToNode) {
  FakeBroker broker;
  FakeStarter starter;
  ClusterService cluster(broker, starter);
  cluster.create(10, kNoParent);

  cluster.search(10, "abracadabra", "abra");
  EXPECT_EQ(broker.sent.back().command, Command::Search);
  EXPECT_EQ(broker.sent.back().pattern, "abra");
  EXPECT_EQ(cluster.search(99, "a", "a").status, Status::NotFound);
}

TEST(ClusterService, StopAllStopsRoots) {
  FakeBroker broker;
  FakeStarter starter;
  ClusterService cluster(broker, starter);
  cluster.create(10, kNoParent);
  broker.answer.pid = 120;
  cluster.create(20, 10);

  cluster.stopAll();
  EXPECT_EQ(starter.stopped, std::vector<int>({110}));
}
