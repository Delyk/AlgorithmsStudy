#include <gtest/gtest.h>
#include <random>
#include "BalancesTrees.hpp"
using namespace std;
using pairs = pair<vector<int>, ABL<int>>;

class ABL_test : public ::testing::TestWithParam<pairs>
{
    void SetUp() override
    {
    
    }
};

INSTANTIATE_TEST_SUITE_P(
    Params, ABL_test,
    ::testing::Values(
        pairs{vector<int>{}, ABL<int>{}},
        pairs{vector<int>{10}, ABL<int>{10}},
        pairs{vector<int>{10, 20, 30}, ABL<int>{30, 20, 10}},
        pairs{vector<int>{30, 40, 50}, ABL<int>{30, 40, 50}},
        pairs{vector<int>{20, 25, 30}, ABL<int>{30, 20, 25}},
        pairs{vector<int>{30, 35, 40}, ABL<int>{30, 40, 35}},
        pairs{vector<int>{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, ABL<int>{8, 4, 3, 6, 10, 2, 5, 1, 9, 7}}));

TEST_P(ABL_test, ConstructorMove)
{
    pair<vector<int>, ABL<int>> s = GetParam();
    ABL<int> copy = s.second;
    vector<int> c{s.first};
    ABL<int> t{move(copy)};
    ASSERT_TRUE(copy.empty());
    if (c.empty() && t.empty())
    {
        SUCCEED();
        return;
    }
    int i = 0;
    for (int n : t)
    {
        EXPECT_EQ(n, c[i]);
        if (i < c.size())
        {
            i++;
        }
        else
        {
            FAIL();
        }
    }
}

TEST_P(ABL_test, AssignmentCopy)
{
    pair<vector<int>, ABL<int>> s = GetParam();
    vector<int> c{s.first};
    ABL<int> t{50, 69};
    t = s.second;
    if (c.empty() && t.empty())
    {
        SUCCEED();
        return;
    }
    int i = 0;
    for (int n : t)
    {
        EXPECT_EQ(n, c[i]);
        if (i < c.size())
        {
            i++;
        }
        else
        {
            FAIL();
        }
    }
}

TEST_P(ABL_test, AssignmentMove)
{
    pair<vector<int>, ABL<int>> s = GetParam();
    ABL<int> copy = s.second;
    vector<int> c{s.first};
    ABL<int> t{50, 69};
    t = move(copy);
    ASSERT_TRUE(copy.empty());
    if (c.empty() && t.empty())
    {
        SUCCEED();
        return;
    }
    int i = 0;
    for (int n : t)
    {
        EXPECT_EQ(n, c[i]);
        if (i < c.size())
        {
            i++;
        }
        else
        {
            FAIL();
        }
    }
}

TEST_P(ABL_test, MaxMin)
{
    pair<vector<int>, ABL<int>> s = GetParam();
    if (s.first.empty() && s.second.empty())
    {
        EXPECT_ANY_THROW(s.second.min());
        EXPECT_ANY_THROW(s.second.max());
        SUCCEED();
        return;
    }
    int max = *(s.first.rbegin());
    int min = *(s.first.begin());
    EXPECT_EQ(max, s.second.max());
    EXPECT_EQ(min, s.second.min());
}

TEST_P(ABL_test, FindTest)
{
    pair<vector<int>, ABL<int>> s = GetParam();
    if (s.first.empty() && s.second.empty())
    {
        EXPECT_ANY_THROW(s.second.find(10));
        SUCCEED();
        return;
    }
    int i = 0;
    for (int n : s.first)
    {
        EXPECT_TRUE(s.second.find(n));
    }
}