/*
 * LeetCode 72 - Edit Distance
 * https://leetcode.com/problems/edit-distance/
 *
 * Given two strings, word1 and word2, return the minimum number of operations
 * needed to convert word1 into word2. Each operation may insert one character,
 * delete one character, or replace one character.
 *
 * Constraints:
 *   0 <= word1.length, word2.length <= 500
 *   word1 and word2 contain only lowercase English letters.
 *
 * Example:
 *   Input: word1 = "horse", word2 = "ros"
 *   Output: 3
 *   Why: Replace h with r, remove the extra r, and remove e.
 */

#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Solution {
    int minDistanceRecursive(string& word1, string& word2, int n, int m) {
        if (n == 0 | m == 0)
            return 0;
    }

  public:
    int minDistance(string word1, string word2) {
        int n = word1.length();
        int m = word2.length();

        return minDistanceRecursive(word1, word2, n, m);
    }
};

struct TestCase {
    string word1;
    string word2;
    int expected;
    string description;
};

int main() {
    const vector<TestCase> testCases = {
        {"horse", "ros", 3, "LeetCode example 1"},
        {"intention", "execution", 5, "LeetCode example 2"},
        {"", "", 0, "both words empty"},
        {"", "abc", 3, "insert every character"},
        {"abc", "", 3, "delete every character"},
        {"abc", "abc", 0, "identical words"},
        {"a", "b", 1, "single replacement"},
        {"kitten", "sitting", 3, "insertions and replacements"},
        {"saturday", "sunday", 3, "deletions and replacement"},
        {"sea", "eat", 2, "one deletion and one insertion"},
    };

    int passed = 0;
    for (size_t i = 0; i < testCases.size(); ++i) {
        Solution solution;
        const int actual = solution.minDistance(testCases[i].word1, testCases[i].word2);
        const bool success = actual == testCases[i].expected;

        cout << (success ? "PASS" : "FAIL") << " | test " << i + 1 << " | "
             << testCases[i].description << " | word1=\"" << testCases[i].word1 << '"'
             << " | word2=\"" << testCases[i].word2 << '"'
             << " | expected=" << testCases[i].expected << " | actual=" << actual << '\n';

        if (success)
            ++passed;
    }

    cout << "\n" << passed << "/" << testCases.size() << " tests passed\n";
    return passed == static_cast<int>(testCases.size()) ? 0 : 1;
}
