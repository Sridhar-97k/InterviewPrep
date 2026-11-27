/*
 * LeetCode 1657 - Determine if Two Strings Are Close
 * https://leetcode.com/problems/determine-if-two-strings-are-close/
 *
 * Determine whether two strings can be made equal by swapping characters and
 * globally exchanging two character identities already present in the string.
 *
 * Example:
 *   Input: word1 = "abc", word2 = "bca"
 *   Output: true
 *   Why: Character swaps can rearrange word1 into word2.
 */

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    bool closeStrings(string word1, string word2) {

        std::vector<int> freq1(26, 0);
        std::vector<int> freq2(26, 0);
        std::vector<bool> exists1(26, false);
        std::vector<bool> exists2(26, false);
        for (char c : word1) {
            freq1[c - 'a']++;
            exists1[c - 'a'] = true;
        }

        for (char c : word2) {
            freq2[c - 'a']++;
            exists2[c - 'a'] = true;
        }
        if (exists1 != exists2) // this has to be the same because a swap would ensure that both alphabets are maintaining the count
            return false;

        std::sort(freq1.begin(), freq1.end());
        std::sort(freq2.begin(), freq2.end());
        if (freq1 != freq2)
            return false;
        return true;
    }
};

struct TestCase {
    string word1;
    string word2;
    bool expected;
    string description;
};

int main() {
    const vector<TestCase> testCases = {
        {"abc", "bca", true, "same letters rearranged"},
        {"a", "aa", false, "different lengths and frequencies"},
        {"cabbba", "abbccc", true, "LeetCode example with swappable frequencies"},
        {"cabbba", "aabbss", false, "different character sets"},
        {"uau", "ssx", false, "same frequency pattern but different letters"},
        {"abbccc", "aabbbc", true, "same character set and frequency multiset"},
        {"abc", "abd", false, "one different character"},
        {"aaaa", "bbbb", false, "equal counts but disjoint character sets"},
        {"abbzzca", "babzzcz", false, "same characters but different frequency multisets"},
        {"zzzz", "zzzz", true, "identical strings"},
    };

    int passed = 0;
    cout << boolalpha;

    for (size_t i = 0; i < testCases.size(); ++i) {
        Solution solution;
        const bool actual =
            solution.closeStrings(testCases[i].word1, testCases[i].word2);
        const bool success = actual == testCases[i].expected;

        cout << (success ? "PASS" : "FAIL")
             << " | test " << i + 1
             << " | " << testCases[i].description
             << " | word1=\"" << testCases[i].word1 << '"'
             << " | word2=\"" << testCases[i].word2 << '"'
             << " | expected=" << testCases[i].expected
             << " | actual=" << actual << '\n';

        if (success)
            ++passed;
    }

    cout << "\n" << passed << "/" << testCases.size() << " tests passed\n";
    return passed == static_cast<int>(testCases.size()) ? 0 : 1;
}
