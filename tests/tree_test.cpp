#include <gtest/gtest.h>

#include "domain/search.hpp"
#include "domain/tree.hpp"

TEST(Tree, RouteGoesFromRootToNode) {
  Tree tree;
  tree.add(10, kNoParent, 100);
  tree.add(20, 10, 200);
  tree.add(40, 20, 400);
  tree.add(50, kNoParent, 500);

  EXPECT_EQ(tree.routeTo(40), Route({10, 20, 40}));
  EXPECT_TRUE(tree.routeTo(99).empty());
  EXPECT_EQ(tree.rootPids(), std::vector<int>({100, 500}));
}

TEST(Search, FindsOverlappingMatches) {
  EXPECT_EQ(findAll("aaaaa", "aa"), std::vector<size_t>({0, 1, 2, 3}));
  EXPECT_EQ(findAll("abracadabra", "abra"), std::vector<size_t>({0, 7}));
  EXPECT_TRUE(findAll("hello", "xyz").empty());
}
