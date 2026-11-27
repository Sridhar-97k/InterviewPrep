/*
 * LeetCode 11 — Container With Most Water (Medium)
 * https://leetcode.com/problems/container-with-most-water/
 *
 * Given an integer array height, each height[i] represents a vertical
 * line from (i, 0) to (i, height[i]). Choose two lines that, together
 * with the x-axis, enclose the maximum amount of water. The container
 * cannot be slanted. Return the maximum area.
 *
 * Official constraints:
 *   n == height.length
 *   2 <= n <= 10^5
 *   0 <= height[i] <= 10^4
 *
 * Example:
 *   Input: height = [1,8,6,2,5,4,8,3,7]
 *   Output: 49
 *   Why: The lines at indices 1 and 8 have width 7 and limiting height 7.
 *
 * Target complexity: O(n) time; O(1) auxiliary space.
 * Compile and run:
 *   g++ -std=c++17 -O2 -Wall -o sol 0011_container_with_most_water.cpp && ./sol
 *
 * The reference implementation near the end of this file is a SPOILER.
 * Set USE_REFERENCE to 0 to disable reference output comparisons while
 * exploring; by default it calculates expected outputs, not the solution.
 */

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using namespace std;

// ===== YOUR SOLUTION =====
class Solution {
public:
    int maxArea(vector<int>& height) {
        // TODO: implement
        return 0;
    }
};

// ===== TEST INFRA =====
#define USE_REFERENCE 1
constexpr long long TIME_LIMIT_US = 500'000;

struct TestCase {
    string name;
    vector<int> height;
    int expected;
};

int referenceMaxArea(const vector<int>& height);

int runSolution(Solution& solver, vector<int>& height) {
    return solver.maxArea(height);
}

bool equalOutput(int actual, int expected) {
    return actual == expected;
}

string truncateText(const string& s, size_t limit = 200) {
    if (s.size() <= limit) return s;
    return s.substr(0, limit - 3) + "...";
}

string showInput(const vector<int>& values, size_t limit = 200) {
    string s = "[";
    for (size_t i = 0; i < values.size(); ++i) {
        string part = (i ? "," : "") + to_string(values[i]);
        if (s.size() + part.size() + 1 > limit) {
            s += "...";
            break;
        }
        s += part;
    }
    s += "]";
    return truncateText(s, limit);
}

int randomInt(mt19937& rng, int low, int high) {
    return uniform_int_distribution<int>(low, high)(rng);
}

// ===== TEST DATA =====
vector<TestCase> buildTests() {
    vector<TestCase> tests;
    tests.reserve(100);
    auto add = [&](string name, vector<int> height, int expected = -1) {
        if (expected < 0) expected = referenceMaxArea(height);
        tests.push_back({move(name), move(height), expected});
    };

    // Official examples: input and stated output copied verbatim.
    add("official_example_1", {1, 8, 6, 2, 5, 4, 8, 3, 7}, 49);
    add("official_example_2", {1, 1}, 1);

    // Handwritten boundary and structural cases (28).
    add("minimum_all_zero", {0, 0});
    add("minimum_zero_then_one", {0, 1});
    add("minimum_one_then_zero", {1, 0});
    add("minimum_max_height", {10000, 10000});
    add("five_zeros", {0, 0, 0, 0, 0});
    add("three_equal_positive", {7, 7, 7});
    add("eleven_equal_positive", vector<int>(11, 9));
    add("increasing_from_zero", {0, 1, 2, 3, 4, 5, 6});
    add("decreasing_to_zero", {6, 5, 4, 3, 2, 1, 0});
    add("single_interior_spike", {1, 1, 10, 1, 1});
    add("equal_tall_endpoints", {10, 1, 1, 1, 10});
    add("adjacent_tall_pair", {0, 10, 10, 0});
    add("adjacent_max_heights", {10000, 10000, 0, 0});
    add("max_height_ends_zeros", {10000, 0, 0, 0, 10000});
    add("central_zero_gap", {3, 0, 3});
    add("only_one_positive", {0, 0, 9, 0, 0});
    add("paired_central_peaks", {0, 2, 9, 9, 2, 0});
    add("alternating_tall_short", {9, 1, 9, 1, 9, 1, 9});
    add("one_extreme_peak", {10000, 1, 1, 1, 1});
    add("triangular_peak", {0, 3, 6, 9, 6, 3, 0});
    add("symmetric_valley", {10, 7, 3, 0, 3, 7, 10});
    add("two_peaks_across_zero", {5, 0, 5});
    add("positive_heights_at_end", {0, 0, 0, 9999, 10000});
    add("unit_endpoints_far_apart", {1, 0, 0, 0, 1});
    add("six_equal_heights", {3, 3, 3, 3, 3, 3});
    add("classic_equal_outer_walls", {4, 3, 2, 1, 4});
    add("three_line_center_peak", {1, 2, 1});
    add("irregular_peaks", {2, 6, 3, 8, 5, 7, 4, 9, 1});

    mt19937 rng(42);
    // Generated tests progress from small to medium, then a few near-limit.
    for (int k = 0; k < 70; ++k) {
        int n = 0;
        if (k < 25) n = randomInt(rng, 2, 12);
        else if (k < 45) n = randomInt(rng, 13, 100);
        else if (k < 62) n = randomInt(rng, 101, 850);
        else if (k < 67) n = randomInt(rng, 1000, 2400);
        else n = (k == 67 ? 50000 : k == 68 ? 99991 : 100000);

        vector<int> height(n, 0);
        int kind = k % 7;
        string pattern;
        if (k >= 67) {
            // Large tests remain tractable for the pair-enumerating oracle.
            // No special-case implementation is needed in the user stub.
            pattern = "sparse_near_limit";
            int count = randomInt(rng, 2, 12);
            for (int j = 0; j < count; ++j) {
                int idx = randomInt(rng, 0, n - 1);
                height[idx] = randomInt(rng, 1, 10000);
            }
            height.front() = randomInt(rng, 1, 10000);
            height.back() = randomInt(rng, 1, 10000);
        } else if (kind == 0) {
            pattern = "uniform_random";
            for (int& value : height) value = randomInt(rng, 0, 10000);
        } else if (kind == 1) {
            pattern = "many_zeros";
            for (int& value : height) {
                value = randomInt(rng, 0, 9) < 7 ? 0 : randomInt(rng, 1, 10000);
            }
        } else if (kind == 2) {
            pattern = "all_equal";
            fill(height.begin(), height.end(), randomInt(rng, 0, 10000));
        } else if (kind == 3) {
            pattern = "ascending";
            for (int i = 0; i < n; ++i) {
                height[i] = static_cast<int>(10000LL * i / max(1, n - 1));
            }
        } else if (kind == 4) {
            pattern = "descending";
            for (int i = 0; i < n; ++i) {
                height[i] = static_cast<int>(10000LL * (n - 1 - i) / max(1, n - 1));
            }
        } else if (kind == 5) {
            pattern = "alternating";
            for (int i = 0; i < n; ++i) {
                height[i] = (i & 1) ? randomInt(rng, 0, 100) : randomInt(rng, 9000, 10000);
            }
        } else {
            pattern = "small_values";
            for (int& value : height) value = randomInt(rng, 0, 8);
        }
        string name = "generated_" + to_string(k + 1) + "_n" + to_string(n) + "_" + pattern;
        add(move(name), move(height));
    }

    if (tests.size() != 100) {
        throw logic_error("Harness must contain exactly 100 tests");
    }
    return tests;
}

// ===== REFERENCE (SPOILER — naive only) =====
// WARNING: This is the complete brute-force reference implementation.
// It enumerates pairs of nonzero-height lines; every pair containing a zero
// has area zero, so excluding those pairs does not change the maximum.
// Worst case O(n^2) time, O(n) space; it does not use the target technique.
int referenceMaxArea(const vector<int>& height) {
#if USE_REFERENCE
    vector<int> nonzero;
    nonzero.reserve(height.size());
    for (int i = 0; i < static_cast<int>(height.size()); ++i) {
        if (height[i] > 0) nonzero.push_back(i);
    }
    int best = 0;
    for (size_t a = 0; a < nonzero.size(); ++a) {
        for (size_t b = a + 1; b < nonzero.size(); ++b) {
            int i = nonzero[a];
            int j = nonzero[b];
            int area = min(height[i], height[j]) * (j - i);
            best = max(best, area);
        }
    }
    return best;
#else
    (void)height;
    throw logic_error("Reference disabled; USE_REFERENCE must be 1 to generate expected outputs");
#endif
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const auto tests = buildTests();
    Solution solver;
    int passed = 0;
    long long totalUs = 0;
    long long worstUs = -1;
    size_t worstIndex = 0;
    bool overLimit = false;

    cout << "index | name | PASS/FAIL | elapsed | input size\n";
    for (size_t i = 0; i < tests.size(); ++i) {
        const TestCase& tc = tests[i];
        vector<int> input = tc.height;
        auto start = chrono::steady_clock::now();
        int actual = runSolution(solver, input);
        auto finish = chrono::steady_clock::now();
        long long elapsedUs = chrono::duration_cast<chrono::microseconds>(finish - start).count();
        bool ok = equalOutput(actual, tc.expected);
        if (ok) ++passed;
        totalUs += elapsedUs;
        if (elapsedUs > worstUs) {
            worstUs = elapsedUs;
            worstIndex = i;
        }
        if (elapsedUs > TIME_LIMIT_US) overLimit = true;

        cout << (i + 1) << " | " << tc.name << " | " << (ok ? "PASS" : "FAIL")
             << " | " << elapsedUs << " us | " << tc.height.size() << '\n';
        if (!ok) {
            cout << "  input:    " << showInput(tc.height) << '\n';
            cout << "  expected: " << truncateText(to_string(tc.expected)) << '\n';
            cout << "  actual:   " << truncateText(to_string(actual)) << '\n';
        }
    }
    cout << "\nFinal summary: " << passed << "/100 passed"
         << ", total " << totalUs << " us"
         << ", average " << fixed << setprecision(2)
         << (static_cast<double>(totalUs) / tests.size()) << " us"
         << ", slowest #" << (worstIndex + 1) << " (" << tests[worstIndex].name
         << ") " << worstUs << " us\n";
    if (overLimit) {
        cout << "WARNING: at least one case exceeded TIME_LIMIT_US=" << TIME_LIMIT_US << " us\n";
    }
    return passed == 100 ? 0 : 1;
}
