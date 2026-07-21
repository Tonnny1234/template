#include <bits/stdc++.h>
using namespace std;

#include "../DSU.cpp"
#include "test_framework.h"

TEST(dsu_initial_state) {
    DSU d(5);
    for (int i = 1; i <= 5; ++i) {
        CHECK_EQ(d.fnd(i), i);      // every node is its own root
        CHECK_EQ(d.get_sz(i), 1);   // every set has size 1
    }
}

TEST(dsu_merge_returns_status) {
    DSU d(5);
    CHECK_EQ(d.merge(1, 2), true);  // distinct sets merge
    CHECK_EQ(d.merge(1, 2), false); // already in same set
    CHECK_EQ(d.merge(2, 1), false);
}

TEST(dsu_merge_unions_sets) {
    DSU d(6);
    d.merge(1, 2);
    d.merge(2, 3);
    CHECK_EQ(d.fnd(1), d.fnd(3));       // transitively connected
    CHECK_EQ(d.get_sz(1), 3);
    CHECK_EQ(d.get_sz(3), 3);
    CHECK(d.fnd(1) != d.fnd(4));        // 4 remains separate
    CHECK_EQ(d.get_sz(4), 1);
}

TEST(dsu_two_components) {
    DSU d(6);
    d.merge(1, 2);
    d.merge(3, 4);
    d.merge(5, 6);
    CHECK(d.fnd(1) != d.fnd(3));
    d.merge(2, 3);
    CHECK_EQ(d.fnd(1), d.fnd(4));
    CHECK_EQ(d.get_sz(1), 4);
    CHECK_EQ(d.get_sz(5), 2);
}

TEST(dsu_size_by_union_by_size) {
    DSU d(10);
    // Build one component of size 4 and merge with a singleton.
    d.merge(1, 2);
    d.merge(3, 4);
    d.merge(1, 3);
    CHECK_EQ(d.get_sz(1), 4);
    CHECK_EQ(d.merge(5, 1), true);
    CHECK_EQ(d.get_sz(5), 5);
    for (int i = 1; i <= 5; ++i) CHECK_EQ(d.fnd(i), d.fnd(1));
}

int main() { return tf::run_all(); }
