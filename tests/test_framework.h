// Minimal single-header unit-test framework for the template snippets.
//
// Usage:
//   #include "test_framework.h"
//   TEST(name_of_test) { CHECK_EQ(expr, expected); CHECK(cond); }
//   int main(){ return tf::run_all(); }
//
// It has no external dependencies so the competitive-programming snippets
// can be compiled and exercised with a plain g++ invocation.
#pragma once

#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace tf {

struct TestCase {
    std::string name;
    std::function<void()> fn;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

inline int& current_failures() {
    static int failures = 0;
    return failures;
}

struct Registrar {
    Registrar(const std::string& name, std::function<void()> fn) {
        registry().push_back({name, std::move(fn)});
    }
};

inline void report_failure(const std::string& msg) {
    ++current_failures();
    std::cerr << "    FAIL: " << msg << "\n";
}

inline int run_all() {
    int failed_tests = 0;
    for (auto& t : registry()) {
        current_failures() = 0;
        t.fn();
        if (current_failures() == 0) {
            std::cout << "[ PASS ] " << t.name << "\n";
        } else {
            std::cout << "[ FAIL ] " << t.name << " (" << current_failures()
                      << " check(s) failed)\n";
            ++failed_tests;
        }
    }
    std::cout << "\n" << (registry().size() - failed_tests) << "/"
              << registry().size() << " test(s) passed.\n";
    return failed_tests == 0 ? 0 : 1;
}

}  // namespace tf

#define TF_CONCAT_INNER(a, b) a##b
#define TF_CONCAT(a, b) TF_CONCAT_INNER(a, b)

#define TEST(name)                                                        \
    static void name();                                                   \
    static tf::Registrar TF_CONCAT(name##_reg_, __LINE__)(#name, name);   \
    static void name()

#define CHECK(cond)                                                       \
    do {                                                                  \
        if (!(cond)) {                                                    \
            std::ostringstream oss_;                                      \
            oss_ << "CHECK(" #cond ") at " << __FILE__ << ":" << __LINE__;\
            tf::report_failure(oss_.str());                              \
        }                                                                 \
    } while (0)

#define CHECK_EQ(actual, expected)                                        \
    do {                                                                  \
        auto actual_ = (actual);                                          \
        auto expected_ = (expected);                                      \
        if (!(actual_ == expected_)) {                                    \
            std::ostringstream oss_;                                      \
            oss_ << "CHECK_EQ(" #actual ", " #expected ") at " << __FILE__\
                 << ":" << __LINE__ << " -> got " << actual_              \
                 << ", expected " << expected_;                          \
            tf::report_failure(oss_.str());                              \
        }                                                                 \
    } while (0)
