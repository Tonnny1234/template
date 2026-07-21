#include <bits/stdc++.h>
using namespace std;

#include "../binpow.cpp"
#include "test_framework.h"

TEST(binpow_base_cases) {
    CHECK_EQ(binpow(2, 0), 1LL);   // anything^0 == 1
    CHECK_EQ(binpow(0, 5), 0LL);   // 0^positive == 0
    CHECK_EQ(binpow(1, 100), 1LL); // 1^n == 1
    CHECK_EQ(binpow(5, 1), 5LL);   // a^1 == a
}

TEST(binpow_small_powers) {
    CHECK_EQ(binpow(2, 10), 1024LL);
    CHECK_EQ(binpow(3, 4), 81LL);
    CHECK_EQ(binpow(7, 3), 343LL);
    CHECK_EQ(binpow(10, 9), 1000000000LL);
}

TEST(binpow_negative_base) {
    CHECK_EQ(binpow(-2, 3), -8LL); // odd exponent keeps sign
    CHECK_EQ(binpow(-2, 4), 16LL); // even exponent is positive
    CHECK_EQ(binpow(-1, 5), -1LL);
    CHECK_EQ(binpow(-1, 6), 1LL);
}

TEST(binpow_matches_reference) {
    for (long long a = -6; a <= 6; ++a) {
        for (long long b = 0; b <= 12; ++b) {
            long long expected = 1;
            for (long long i = 0; i < b; ++i) expected *= a;
            CHECK_EQ(binpow(a, b), expected);
        }
    }
}

int main() { return tf::run_all(); }
