#include <bits/stdc++.h>
using namespace std;

#include "../fenwick.cpp"
#include "test_framework.h"

TEST(fenwick_empty_is_zero) {
    Fenwick<long long> f(10);
    for (int i = 1; i <= 10; ++i) CHECK_EQ(f.qry(i), 0LL);
}

TEST(fenwick_single_update) {
    Fenwick<long long> f(10);
    f.upd(3, 5);
    CHECK_EQ(f.qry(2), 0LL);   // prefix before the update
    CHECK_EQ(f.qry(3), 5LL);   // prefix including the update
    CHECK_EQ(f.qry(10), 5LL);  // full prefix
}

TEST(fenwick_prefix_sums) {
    Fenwick<long long> f(8);
    long long vals[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8}; // 1-indexed
    for (int i = 1; i <= 8; ++i) f.upd(i, vals[i]);
    long long running = 0;
    for (int i = 1; i <= 8; ++i) {
        running += vals[i];
        CHECK_EQ(f.qry(i), running);
    }
}

TEST(fenwick_range_query_via_difference) {
    Fenwick<long long> f(8);
    for (int i = 1; i <= 8; ++i) f.upd(i, i); // values 1..8
    // sum over [3, 6] = 3+4+5+6 = 18
    CHECK_EQ(f.qry(6) - f.qry(2), 18LL);
}

TEST(fenwick_accumulates_repeated_updates) {
    Fenwick<long long> f(5);
    f.upd(2, 10);
    f.upd(2, -3);
    f.upd(4, 7);
    CHECK_EQ(f.qry(1), 0LL);
    CHECK_EQ(f.qry(2), 7LL);
    CHECK_EQ(f.qry(3), 7LL);
    CHECK_EQ(f.qry(5), 14LL);
}

TEST(fenwick_int_specialization) {
    Fenwick<int> f(4);
    f.upd(1, 100);
    f.upd(4, 25);
    CHECK_EQ(f.qry(4), 125);
}

int main() { return tf::run_all(); }
