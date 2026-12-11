#include <gtest/gtest.h>
#include "BalancesTrees.hpp"
using namespace std;

class ABL_test : public ::testing::Test {
    ABL<int> small_right{30, 40, 50, 60};
    ABL<int> small_left{30, 20, 10, 5};
    ABL<int> big_right{30, 40, 35};
    ABL<int> big_left{30, 20, 25};
    void SetUp() override {

    }
};

TEST_F(ABL_test, Basic) {

}