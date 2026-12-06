#include <gtest/gtest.h>
#include "BalancesTrees.hpp"
using namespace std;

class ABL_test : public ::testing::Test {
    ABL<int> small_left{10, 5, 20, 15, 30, 40};
    ABL<int> small_right{15, 10, 20, 5, 12, 2};
    void SetUp() override {

    }
};

TEST_F(ABL_test, Basic) {

}