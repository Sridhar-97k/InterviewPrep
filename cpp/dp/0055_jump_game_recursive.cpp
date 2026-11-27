/*
 * LeetCode 55 - Jump Game
 * https://leetcode.com/problems/jump-game/
 *
 * Starting at index 0, determine whether the last array index is reachable
 * when nums[i] is the maximum jump length from index i.
 *
 * Example:
 *   Input: nums = [2,3,1,1,4]
 *   Output: true
 *   Why: Jump from index 0 to 1, then from index 1 to the last index.
 */

#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Solution {

public:
    bool jumpRecursive(int currentPosition, vector<int>& nums) {
        int n = nums.size();
        if (currentPosition >= (n - 1))
            return true;

        int jumpsUpto = nums[currentPosition];
        bool foundSolution = false;
        for (int jump = 1; jump <= jumpsUpto; jump++) {
            foundSolution = foundSolution ||
                            jumpRecursive(currentPosition + jump, nums);
        }
        return foundSolution;
    }

    bool canJump(vector<int>& nums) {
        int n = nums.size();

        if (n == 1)
            return true;
        return jumpRecursive(0, nums);
    }
};

struct TestCase {
    vector<int> nums;
    bool expected;
    string description;
};

static string vectorToString(const vector<int>& nums) {
    string result = "[";
    for (size_t i = 0; i < nums.size(); ++i) {
        if (i > 0)
            result += ", ";
        result += to_string(nums[i]);
    }
    return result + "]";
}

int main() {
    const vector<TestCase> testCases = {
        {{2, 3, 1, 1, 4}, true, "standard reachable case"},
        {{3, 2, 1, 0, 4}, false, "blocked by a zero"},
        {{0}, true, "already at the final index"},
        {{0, 1}, false, "cannot leave the first index"},
        {{1, 0}, true, "one exact jump"},
        {{2, 0, 0}, true, "jump directly to the end"},
        {{1, 1, 0, 1}, false, "forced to stop before the end"},
        {{2, 0, 1, 0}, true, "jump over an intermediate zero"},
        {{5, 0, 0}, true, "jump beyond the final index"},
    };

    int passed = 0;
    for (size_t i = 0; i < testCases.size(); ++i) {
        vector<int> nums = testCases[i].nums;
        Solution solution;
        const bool actual = solution.canJump(nums);
        const bool success = actual == testCases[i].expected;

        cout << (success ? "PASS" : "FAIL")
             << " | test " << i + 1
             << " | " << testCases[i].description
             << " | nums=" << vectorToString(nums)
             << " | expected=" << boolalpha << testCases[i].expected
             << " | actual=" << actual << '\n';

        if (success)
            ++passed;
    }

    cout << "\n" << passed << "/" << testCases.size() << " tests passed\n";
    return passed == static_cast<int>(testCases.size()) ? 0 : 1;
}
