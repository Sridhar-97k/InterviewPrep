/*
 * LeetCode 1475 - Final Prices With a Special Discount in a Shop
 * https://leetcode.com/problems/final-prices-with-a-special-discount-in-a-shop/
 *
 * For each price, subtract the first following price that is less than or equal
 * to it; leave the price unchanged if no qualifying discount exists.
 *
 * Example:
 *   Input: prices = [8,4,6,2,3]
 *   Output: [4,2,4,2,3]
 *   Why: Price 8 uses the following 4 as its discount, and 6 uses 2.
 */

#include <iostream>
#include <stack>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    vector<int> finalPrices(vector<int>& prices) {

        stack<int> st;
        vector<int> answer = prices;

        for (int i = 0; i < static_cast<int>(prices.size()); i++) {
            while (!st.empty() && prices[st.top()] >= prices[i]) {
                int index = st.top();
                answer[index] = prices[st.top()] - prices[i];
                st.pop();
            }
            st.push(i);
        }
        return answer;
    }
};

struct TestCase {
    vector<int> prices;
    vector<int> expected;
    string description;
};

static string vectorToString(const vector<int>& values) {
    string result = "[";
    for (size_t i = 0; i < values.size(); ++i) {
        if (i > 0)
            result += ", ";
        result += to_string(values[i]);
    }
    return result + "]";
}

int main() {
    const vector<TestCase> testCases = {
        {{8, 4, 6, 2, 3}, {4, 2, 4, 2, 3}, "LeetCode example 1"},
        {{1, 2, 3, 4, 5}, {1, 2, 3, 4, 5}, "strictly increasing prices"},
        {{10, 1, 1, 6}, {9, 0, 1, 6}, "LeetCode example 3"},
        {{5}, {5}, "single price"},
        {{3, 3}, {0, 3}, "equal next price qualifies as a discount"},
        {{5, 4, 3, 2, 1}, {1, 1, 1, 1, 1}, "strictly decreasing prices"},
        {{4, 7, 1, 9, 2}, {3, 6, 1, 7, 2}, "mixed prices"},
        {{2, 3, 1, 2, 4, 2}, {1, 2, 1, 0, 2, 2},
         "multiple pending prices resolved by later discounts"},
    };

    int passed = 0;
    for (size_t i = 0; i < testCases.size(); ++i) {
        vector<int> prices = testCases[i].prices;
        Solution solution;
        const vector<int> actual = solution.finalPrices(prices);
        const bool success = actual == testCases[i].expected;

        cout << (success ? "PASS" : "FAIL")
             << " | test " << i + 1
             << " | " << testCases[i].description
             << " | prices=" << vectorToString(testCases[i].prices)
             << " | expected=" << vectorToString(testCases[i].expected)
             << " | actual=" << vectorToString(actual) << '\n';

        if (success)
            ++passed;
    }

    cout << "\n" << passed << "/" << testCases.size() << " tests passed\n";
    return passed == static_cast<int>(testCases.size()) ? 0 : 1;
}
