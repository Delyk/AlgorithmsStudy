#include <gtest/gtest.h>
#include "huffman.hpp"
#include <locale>
#include <iostream>
#include <string>
#include <codecvt>
using namespace std;

struct Check
{
    string s;
    map<char32_t, vector<bool>> check_codes;
};

class HuffmanTest : public ::testing::TestWithParam<Check>
{
protected:
    huffman h;

    void SetUp() override
    {
        h.setString(GetParam().s);
        h.make_tree();
        h.getCodes();
    }
};

INSTANTIATE_TEST_SUITE_P(
    Huffman,
    HuffmanTest,
    ::testing::Values(
        Check{
            "abracadabra",
            {{'a', {0}},
             {'r', {1, 0}},
             {'b', {1, 1, 1}},
             {'c', {1, 1, 0, 0}},
             {'d', {1, 1, 0, 1}}}},
            Check{
                "the quick brown fox",
                {
                    {' ', {1, 1, 0}},
                    {'e', {0, 1, 0, 0}},
                    {'f', {0, 1, 0, 1}},
                    {'h', {0, 0, 0, 0}},
                    {'i', {0, 0, 0, 1}},
                    {'k', {0, 1, 1, 0}},
                    {'n', {0, 1, 1, 1}},
                    {'o', {0, 0, 1}},
                    {'q', {1, 0, 0, 0}},
                    {'r', {1, 0, 0, 1}},
                    {'t', {1, 1, 1, 1, 0}},
                    {'u', {1, 1, 1, 1, 1}},
                    {'w', {1, 0, 1, 0}},
                    {'x', {1, 0, 1, 1}},
                    {'b', {1, 1, 1, 0, 0}},
                    {'c', {1, 1, 1, 0, 1}}
                }
            } ));

TEST_P(HuffmanTest, CodesCheck)
{
    map<char32_t, vector<bool>> check = GetParam().check_codes;
    map<char32_t, vector<bool>> codes = h.Codes();
    ASSERT_EQ(check.size(), codes.size());
    for (const auto &[ch, v] : codes)
    {
        try
        {
            vector<bool> xv = check.at(ch);
            ASSERT_EQ(xv.size(), v.size());
            for (int i = 0; i < xv.size(); i++)
            {
                EXPECT_EQ(v[i], xv[i]);
            }
        }
        catch (out_of_range &e)
        {
            cerr << e.what() << endl;
            FAIL();
        }
    }
}