/*
 * LeetCode 1679 — Max Number of K-Sum Pairs (Medium)
 * https://leetcode.com/problems/max-number-of-k-sum-pairs/
 * Given nums and k, repeatedly remove two distinct array elements summing to k.
 * Return the maximum number of removals. Each element can be used at most once.
 *
 * Official constraints:
 *   1 <= nums.length <= 100000
 *   1 <= nums[i] <= 1000000000
 *   1 <= k <= 1000000000
 *
 * Example:
 *   Input: nums = [1,2,3,4], k = 5
 *   Output: 2
 *   Why: Removing pairs (1,4) and (2,3) performs two operations.
 * Target complexity: O(n) expected time, O(n) auxiliary space.
 *
 * Compile and run:
 * g++ -std=c++17 -O2 -Wall -o sol 1679_max_number_of_k_sum_pairs.cpp && ./sol
 *
 * Edit only the YOUR SOLUTION section. There are exactly 100 tests.
 */

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
using namespace std;

// ===== YOUR SOLUTION =====
class Solution {
public:
    int maxOperations(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        int count = 0;

        for (int num : nums) {
            int complement = k - num;

            if (freq[complement] > 0) {
                freq[complement]--;
                count++;
            } else {
                freq[num]++;
            }
        }
        return count;
    }
};

// ===== TEST INFRA =====
constexpr long long TIME_LIMIT_US = 150000;
struct TestCase {
    string name;
    vector<int> nums;
    int k;
    int expected;
};

static string clipped(const string& s, size_t limit = 200) {
    if (s.size() <= limit) return s;
    return s.substr(0, limit - 3) + "...";
}
static string showArray(const vector<int>& a, size_t limit = 200) {
    string out = "[";
    for (size_t i = 0; i < a.size(); ++i) {
        string next = (i ? "," : "") + to_string(a[i]);
        if (out.size() + next.size() + 1 > limit) {
            out += ",...";
            break;
        }
        out += next;
    }
    out += "]";
    return clipped(out, limit);
}
static string showInput(const TestCase& t) {
    return clipped("nums=" + showArray(t.nums, 182) + ", k=" + to_string(t.k));
}
static int invoke(Solution& solver, const TestCase& tc) {
    vector<int> nums = tc.nums; // LeetCode allows the solution to mutate nums.
    return solver.maxOperations(nums, tc.k);
}
static bool validate(const TestCase& tc, int actual) {
    return actual == tc.expected;
}

// Declaration only; the intentionally slow SPOILER implementation is below.
static int naiveReference(const vector<int>& nums, int k);

// ===== TEST DATA =====
static vector<TestCase> buildTests() {
    vector<TestCase> tests;
    tests.reserve(100);
    auto fixed = [&](const string& name, vector<int> nums, int k, int expected) {
        tests.push_back({name, std::move(nums), k, expected});
    };
    auto generated = [&](const string& name, vector<int> nums, int k) {
        int expected = naiveReference(nums, k);
        tests.push_back({name, std::move(nums), k, expected});
    };

    // Official LeetCode examples, including their stated outputs.
    fixed("official_example_1", {1, 2, 3, 4}, 5, 2);
    fixed("official_example_2", {3, 1, 3, 4, 3}, 6, 1);

    // Handwritten cases; all values follow the official constraints.
    fixed("singleton", {1}, 2, 0);
    fixed("two_numbers_match", {2, 7}, 9, 1);
    fixed("two_numbers_miss", {2, 7}, 10, 0);
    fixed("all_equal_even", {1, 1, 1, 1, 1, 1}, 2, 3);
    fixed("all_equal_odd", {1, 1, 1, 1, 1}, 2, 2);
    fixed("all_equal_wrong_target", {5, 5, 5, 5, 5, 5}, 8, 0);
    fixed("all_unique_no_pairs", {1, 2, 3, 4, 5}, 100, 0);
    fixed("all_unique_even", {1, 2, 3, 4, 5, 6}, 7, 3);
    fixed("all_unique_odd", {1, 2, 3, 4, 5}, 6, 2);
    fixed("unbalanced_frequency", {1, 1, 1, 4}, 5, 1);
    fixed("balanced_frequency", {1, 1, 4, 4}, 5, 2);
    fixed("same_value_self_pair", {2, 2, 2, 2, 2}, 4, 2);
    fixed("multiple_complement_groups", {1, 2, 2, 3, 3, 4}, 5, 3);
    fixed("smallest_target_impossible", {1, 1, 1}, 1, 0);
    fixed("one_and_large_complement", {1, 999999999}, 1000000000, 1);
    fixed("maximum_values_cannot_match", {1000000000, 1000000000}, 1000000000, 0);
    fixed("interleaved_complements", {4, 1, 4, 1, 4, 1}, 5, 3);
    fixed("single_self_pair_with_noise", {2, 3, 3, 3, 4}, 6, 2);
    fixed("self_pair_plus_other_pair", {3, 3, 3, 1, 5}, 6, 2);
    fixed("one_extra_on_other_side", {2, 2, 2, 3, 3, 3, 3}, 5, 3);
    fixed("one_pair_three_numbers", {1, 2, 3}, 4, 1);
    fixed("five_distinct_pairs", {1, 9, 2, 8, 3, 7, 4, 6, 5, 5}, 10, 5);
    fixed("large_target_self_complement", {499999999, 500000001, 500000000, 500000000}, 1000000000, 2);
    fixed("target_below_all_elements", {9, 10, 11, 12}, 3, 0);

    mt19937 rng(42);
    auto randInt = [&](int lo, int hi) -> int {
        return uniform_int_distribution<int>(lo, hi)(rng);
    };

    // Deterministic small -> medium randomized tests.
    // Four near-limit generated tests are appended afterward.
    int serial = 0;
    while (tests.size() < 96) {
        int n = serial < 24 ? randInt(1, 16)
              : serial < 48 ? randInt(17, 100)
                            : randInt(101, 1800);
        int kind = serial % 8;
        int k = (kind == 0 ? 1 : kind == 1 ? 2 :
                 kind == 6 ? 1000000000 : kind == 7 ? 999999937 : randInt(3, 120));
        vector<int> nums;
        nums.reserve(static_cast<size_t>(n));
        for (int i = 0; i < n; ++i) {
            int v;
            if (kind == 0) v = randInt(1, 15);
            else if (kind == 1) v = 1;
            else if (kind == 2) v = randInt(1, 10);
            else if (kind == 3) v = randInt(1, 120);
            else if (kind == 4) v = randInt(1, 1000);
            else if (kind == 5) v = randInt(1, 1000000000);
            else if (kind == 6) v = randInt(1, 1000000000);
            else v = (i % 4 < 2) ? 499999968 : randInt(1, 999999937);
            nums.push_back(v);
        }
        generated("generated_" + to_string(++serial) + "_kind_" + to_string(kind), std::move(nums), k);
    }

    // Near-limit tests intentionally keep matching partners adjacent, so the
    // quadratic reference checker can handle 100000 elements during setup.
    const vector<pair<int, int>> nearLimit = {
        {100000, 1000000000},
        {99999, 999999937},
        {90000, 500000000},
        {80001, 60000}
    };
    for (size_t caseId = 0; caseId < nearLimit.size(); ++caseId) {
        int n = nearLimit[caseId].first;
        int k = nearLimit[caseId].second;
        vector<int> nums;
        nums.reserve(static_cast<size_t>(n));
        for (int j = 0; j < n / 2; ++j) {
            int first = randInt(1, k - 1);
            int second = k - first;
            if (j % 2 == 0) swap(first, second);
            nums.push_back(first);
            nums.push_back(second);
        }
        if (n % 2) nums.push_back(1000000000);
        generated("near_limit_adjacent_pairs_" + to_string(n), std::move(nums), k);
    }

    if (tests.size() != 100) throw logic_error("Test count is not exactly 100");
    // Cross-check the handwritten expectations against the independent oracle.
    for (size_t i = 0; i < 26; ++i) {
        if (tests[i].expected != naiveReference(tests[i].nums, tests[i].k)) {
            throw logic_error("Incorrect fixed expectation: " + tests[i].name);
        }
    }
    return tests;
}

// ===== REFERENCE (SPOILER — naive only) =====
// Set to 1 to enable the independent brute-force oracle for test generation.
#define USE_REFERENCE 1
#if USE_REFERENCE
static int naiveReference(const vector<int>& nums, int k) {
    const int n = static_cast<int>(nums.size());
    vector<bool> removed(static_cast<size_t>(n), false);
    int operations = 0;
    // Intentionally quadratic: search every later available element.
    // This is an oracle, NOT the expected efficient interview solution.
    for (int i = 0; i < n; ++i) {
        if (removed[static_cast<size_t>(i)]) continue;
        for (int j = i + 1; j < n; ++j) {
            if (!removed[static_cast<size_t>(j)] &&
                static_cast<long long>(nums[static_cast<size_t>(i)]) +
                    nums[static_cast<size_t>(j)] == k) {
                removed[static_cast<size_t>(i)] = true;
                removed[static_cast<size_t>(j)] = true;
                ++operations;
                break;
            }
        }
    }
    return operations;
}
#endif

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const vector<TestCase> tests = buildTests();
    Solution solver;
    int passed = 0;
    long long totalUs = 0;
    long long slowestUs = -1;
    size_t slowestIndex = 0;
    bool overLimit = false;
    for (size_t i = 0; i < tests.size(); ++i) {
        const TestCase& tc = tests[i];
        auto start = chrono::steady_clock::now();
        const int actual = invoke(solver, tc);
        auto end = chrono::steady_clock::now();
        const long long elapsedUs =
            chrono::duration_cast<chrono::microseconds>(end - start).count();
        const bool pass = validate(tc, actual);
        passed += pass ? 1 : 0;
        totalUs += elapsedUs;
        if (elapsedUs > slowestUs) {
            slowestUs = elapsedUs;
            slowestIndex = i;
        }
        if (elapsedUs > TIME_LIMIT_US) overLimit = true;
        cout << (i + 1) << " | " << tc.name << " | "
             << (pass ? "PASS" : "FAIL") << " | " << elapsedUs << " us | n="
             << tc.nums.size() << '\n';
        if (!pass) {
            cout << "  input: " << showInput(tc) << '\n';
            cout << "  expected: " << clipped(to_string(tc.expected)) << '\n';
            cout << "  actual: " << clipped(to_string(actual)) << '\n';
        }
    }
    cout << "Summary: " << passed << "/100"
         << " | total=" << totalUs << " us"
         << " | average=" << (totalUs / static_cast<long long>(tests.size())) << " us"
         << " | slowest=#" << (slowestIndex + 1) << " (" << tests[slowestIndex].name
         << ", " << slowestUs << " us)\n";
    if (overLimit) {
        cout << "WARNING: At least one test exceeded TIME_LIMIT_US="
             << TIME_LIMIT_US << " us\n";
    }
    return passed == 100 ? 0 : 1;
}
