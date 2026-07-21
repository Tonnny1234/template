#include <bits/stdc++.h>
using namespace std;

#include "../modpow.cpp"
#include "test_framework.h"

TEST(modpow_base_cases) {
    CHECK_EQ(modpow(2, 0, 1000), 1LL);  // exponent 0
    CHECK_EQ(modpow(0, 5, 1000), 0LL);  // base 0
    CHECK_EQ(modpow(123, 1, 1000), 123LL % 1000);
    CHECK_EQ(modpow(5, 3, 1), 0LL);     // mod 1 collapses everything to 0
}

TEST(modpow_small_values) {
    CHECK_EQ(modpow(2, 10, 1000), 24LL);   // 1024 % 1000
    CHECK_EQ(modpow(3, 4, 100), 81LL);
    CHECK_EQ(modpow(7, 5, 13), 11LL);      // 16807 % 13
}

TEST(modpow_large_exponent_prime_mod) {
    const long long MOD = 1000000007LL;
    // Fermat's little theorem: a^(p-1) % p == 1 for gcd(a,p)==1.
    CHECK_EQ(modpow(2, MOD - 1, MOD), 1LL);
    CHECK_EQ(modpow(123456, MOD - 1, MOD), 1LL);
}

TEST(modpow_matches_reference) {
    const long long MOD = 97;
    for (long long a = 0; a <= 40; ++a) {
        for (long long b = 0; b <= 20; ++b) {
            long long expected = 1;
            for (long long i = 0; i < b; ++i) expected = (expected * a) % MOD;
            CHECK_EQ(modpow(a, b, MOD), expected);
        }
    }
}

int main() { return tf::run_all(); }
