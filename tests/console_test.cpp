#include <gtest/gtest.h>

#include <sstream>

#include "adapters/console.hpp"
#include "fakes.hpp"

static std::string runConsole(ClusterService &cluster,
                              const std::string &input) {
  std::istringstream in(input);
  std::ostringstream out;
  Console console(cluster, in, out);
  console.run();
  return out.str();
}

TEST(Console, PrintsAnswers) {
  FakeBroker broker;
  FakeStarter starter;
  ClusterService cluster(broker, starter);
  broker.answer.positions = {0, 7};

  EXPECT_EQ(runConsole(cluster, "create 10 -1\ncreate 10\ncreate 20 99\n"
                                "ping 10\nping 99\nfoo\nping x\n"
                                "exec 10\nabracadabra\nabra\n"),
            "Ok: 110\nError: Already exists\nError: Parent not found\n"
            "Ok: 1\nError: Not found\nError: Unknown command\n"
            "Error: Unknown command\nOk:10: 0;7\n");
}

TEST(Console, ReportsUnavailableNodes) {
  FakeBroker broker;
  FakeStarter starter;
  ClusterService cluster(broker, starter);
  cluster.create(10, kNoParent);
  broker.answer = errorResult(Status::Unavailable);

  EXPECT_EQ(runConsole(cluster, "ping 10\ncreate 20 10\nexec 10\nab\nb\n"),
            "Ok: 0\nError: Parent is unavailable\n"
            "Error:10: Node is unavailable\n");
  EXPECT_EQ(runConsole(cluster, "exec 10\nonly text\n"),
            "Error:10: Expected text and pattern\n");
}

TEST(Console, StopsOnExit) {
  FakeBroker broker;
  FakeStarter starter;
  ClusterService cluster(broker, starter);
  EXPECT_EQ(runConsole(cluster, "exit\nfoo\n"), "");
}
