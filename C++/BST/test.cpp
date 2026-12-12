#include <gtest/gtest.h>
#include "BalancesTrees.hpp"
using namespace std;

class ABL_test : public ::testing::TestWithParam<pair<vector<int>, ABL<int>>> {
    void SetUp() override {

    }
};

INSTANTIATE_TEST_SUITE_P(
    Params, ABL_test,
    ::testing::Values(
       {vector<int>{10, 20, 30}, ABL<int>{30, 20, 10}},
       {vector<int>{30, 40, 50}, ABL<int>{30, 40, 50}},
       {vector<int>{20, 25, 30}, ABL<int>{30, 20, 25}},
       {vector<int>{30, 35, 40}, ABL<int>{30, 40, 35}},
    ));


TEST_P(ABL_test, ConstructorMove) {
    pair<vector<int>, ABL<int>> s = GetParam();
    vector<int> c{move(s.first)};
    ABL<int> t{move(s.second)};
}