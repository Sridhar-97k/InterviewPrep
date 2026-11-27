/*
 * LeetCode 1143 - Longest Common Subsequence
 * https://leetcode.com/problems/longest-common-subsequence/
 *
 * Return the length of the longest sequence that appears in both strings in
 * the same relative order, without requiring adjacent characters.
 *
 * Example:
 *   Input: text1 = "abcde", text2 = "ace"
 *   Output: 3
 *   Why: "ace" is a common subsequence of length 3.
 */

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Solution {

public:
    int longestCommonSubsequence(string text1, string text2) {
        int m = text1.size();
        int n = text2.size();

        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (i == 0 || j == 0)
                    dp[i][j] = 0;
                else if (text1[i - 1] == text2[j - 1]) {
                    dp[i][j] = 1 + dp[i - 1][j - 1];

                } else {
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
                }
            }
        }

        return dp[m][n];
    }
};

struct TestCase {
    string text1;
    string text2;
    int expected;
    string description;
};

int main() {
    const vector<TestCase> testCases = {
        {"abcde", "ace", 3, "LeetCode example with a non-contiguous subsequence"},
        {"abc", "abc", 3, "identical strings"},
        {"abc", "def", 0, "no common characters"},
        {"bl", "yby", 1, "one common character"},
        {"ezupkr", "ubmrapg", 2, "mixed characters"},
        {"AGGTAB", "GXTXAYB", 4, "classic GTAB example"},
        {"aaaa", "aa", 2, "repeated characters"},
        {"", "abc", 0, "empty first string"},
        {"abc", "", 0, "empty second string"},
        {"", "", 0, "both strings empty"},
    };

    int passed = 0;
    for (size_t i = 0; i < testCases.size(); ++i) {
        Solution solution;
        const int actual = solution.longestCommonSubsequence(
            testCases[i].text1, testCases[i].text2);
        const bool success = actual == testCases[i].expected;

        cout << (success ? "PASS" : "FAIL")
             << " | test " << i + 1
             << " | " << testCases[i].description
             << " | text1=\"" << testCases[i].text1 << '"'
             << " | text2=\"" << testCases[i].text2 << '"'
             << " | expected=" << testCases[i].expected
             << " | actual=" << actual << '\n';

        if (success)
            ++passed;
    }

    cout << "\n" << passed << "/" << testCases.size() << " tests passed\n";
    return passed == static_cast<int>(testCases.size()) ? 0 : 1;
}
