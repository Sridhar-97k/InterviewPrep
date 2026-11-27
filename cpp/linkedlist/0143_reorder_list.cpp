/*
 * LeetCode 143 — Reorder List (Medium)
 * https://leetcode.com/problems/reorder-list/
 *
 * Given a singly linked list L0 -> L1 -> ... -> L(n-1), rearrange its
 * existing nodes into L0 -> L(n-1) -> L1 -> L(n-2) -> ... .
 * Do not change the value stored in any node; change only the links.
 *
 * Exact LeetCode constraints:
 *   1 <= number of nodes <= 5 * 10^4
 *   1 <= Node.val <= 1000
 *
 * Example:
 *   Input: head = [1,2,3,4]
 *   Output: [1,4,2,3]
 *   Why: Nodes are taken alternately from the front and back of the list.
 *
 * Target: O(n) time, O(1) auxiliary space (excluding the test harness).
 * Compile/run:
 *   g++ -std=c++17 -O2 -Wall -o sol 0143_reorder_list.cpp && ./sol
 *
 * This file contains exactly 100 tests. Edit only YOUR SOLUTION.
 * Reference code below is marked SPOILER and uses extra memory.
 */

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

struct OwnedList {
    ListNode* head = nullptr;
    vector<ListNode*> allocated;
};

OwnedList buildList(const vector<int>& values) {
    OwnedList result;
    result.allocated.reserve(values.size());
    ListNode* tail = nullptr;
    for (int value : values) {
        auto* node = new ListNode(value);
        result.allocated.push_back(node);
        if (tail)
            tail->next = node;
        else
            result.head = node;
        tail = node;
    }
    return result;
}

// Bounded serialization: never loops forever if a candidate creates a cycle.
vector<int> serializeList(ListNode* head, size_t maxNodes) {
    vector<int> out;
    out.reserve(min(maxNodes, static_cast<size_t>(50000)));
    unordered_set<ListNode*> seen;
    for (auto* p = head; p && out.size() < maxNodes && seen.insert(p).second; p = p->next) {
        out.push_back(p->val);
    }
    return out;
}

// Deallocate every originally allocated node exactly once, even if links
// were rearranged, split, or made cyclic by the candidate implementation.
void freeList(OwnedList& list) {
    for (auto* p : list.allocated)
        delete p;
    list.allocated.clear();
    list.head = nullptr;
}

// ===== YOUR SOLUTION =====
class Solution {
  private:
    ListNode* reverseList(ListNode* head) {
        ListNode *curr = head, *prev = nullptr, *next;
        while (curr != nullptr) {
            next = curr->next;
            curr->next = prev;

            prev = curr;
            curr = next;
        }
        return prev;
    }

  public:
    void reorderList(ListNode* head) {
        ListNode *secondHead, *fast = head, *slow = head;
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
        }
        secondHead = slow->next;
        slow->next = nullptr;
        ListNode* firstList = head;
        ListNode* secList = reverseList(secondHead);

        while (secList != nullptr) {
            ListNode* nextF = firstList->next;
            ListNode* nextS = secList->next;

            firstList->next = secList;
            secList->next = nextF;

            firstList = nextF;
            secList = nextS;
        }
    }
};

// ===== TEST INFRA =====
constexpr long long TIME_LIMIT_US = 200000;
constexpr size_t DISPLAY_LIMIT = 200;

struct TestCase {
    string name;
    vector<int> input;
    vector<int> officialExpected;  // Populated only for official examples.
};

struct Expected {
    vector<int> values;
    vector<size_t> originalNodeIndices;
};

struct Observation {
    vector<int> values;
    vector<ListNode*> nodes;
    bool cycle = false;
    bool excessNodes = false;
    bool foreignNode = false;
};

// Adapter: the same allocated nodes are passed to the exact LeetCode method.
void callUserSolution(Solution& solution, ListNode* head) {
    solution.reorderList(head);
}

Observation inspectList(ListNode* head, const vector<ListNode*>& original) {
    Observation out;
    out.values.reserve(original.size());
    out.nodes.reserve(original.size());
    unordered_set<ListNode*> allowed(original.begin(), original.end());
    unordered_set<ListNode*> seen;
    auto* node = head;
    while (node) {
        // Pointer membership is checked before dereferencing a foreign node.
        if (!allowed.count(node)) {
            out.foreignNode = true;
            break;
        }
        if (!seen.insert(node).second) {
            out.cycle = true;
            break;
        }
        if (out.nodes.size() == original.size()) {
            out.excessNodes = true;
            break;
        }
        out.nodes.push_back(node);
        out.values.push_back(node->val);
        node = node->next;
    }
    return out;
}

bool validate(const vector<ListNode*>& original, const vector<int>& input, const Expected& expected,
              const Observation& actual, string& reason) {
    if (actual.foreignNode) {
        reason = "list points to a node outside the original allocation";
        return false;
    }
    if (actual.cycle) {
        reason = "a cycle was created";
        return false;
    }
    if (actual.excessNodes || actual.nodes.size() != original.size()) {
        reason = "the list lost or gained reachable nodes";
        return false;
    }
    for (size_t i = 0; i < actual.nodes.size(); ++i) {
        if (actual.nodes[i] != original[expected.originalNodeIndices[i]]) {
            reason = "node identity/order differs at position " + to_string(i);
            return false;
        }
    }
    // This also rejects implementations which change values despite producing
    // the right apparent order, including lists with duplicate values.
    unordered_map<ListNode*, int> initialValues;
    initialValues.reserve(original.size());
    for (size_t i = 0; i < original.size(); ++i) {
        initialValues.emplace(original[i], input[i]);
    }
    for (size_t i = 0; i < actual.nodes.size(); ++i) {
        if (actual.values[i] != initialValues.at(actual.nodes[i])) {
            reason = "an original node's value was modified";
            return false;
        }
    }
    if (actual.values != expected.values) {
        reason = "values differ from the expected reordering";
        return false;
    }
    return true;
}

string formatValues(const vector<int>& values, size_t maxCharacters = DISPLAY_LIMIT) {
    string result = "[";
    for (size_t i = 0; i < values.size(); ++i) {
        const string next = (i == 0 ? "" : ",") + to_string(values[i]);
        if (result.size() + next.size() + 1 > maxCharacters) {
            result += "... (" + to_string(values.size()) + " total)";
            break;
        }
        result += next;
    }
    result += "]";
    if (result.size() > maxCharacters) {
        result.resize(maxCharacters - 3);
        result += "...";
    }
    return result;
}

// ===== TEST DATA =====
vector<TestCase> makeTests() {
    vector<TestCase> cases;
    cases.reserve(100);
    // The following two test cases are the official examples, verbatim.
    cases.push_back({"official_example_1", {1, 2, 3, 4}, {1, 4, 2, 3}});
    cases.push_back({"official_example_2", {1, 2, 3, 4, 5}, {1, 5, 2, 4, 3}});

    auto add = [&](string name, vector<int> input) {
        cases.push_back({std::move(name), std::move(input), {}});
    };
    auto repeating = [](size_t n, int value) { return vector<int>(n, value); };
    auto ascending = [](size_t n) {
        vector<int> v(n);
        for (size_t i = 0; i < n; ++i)
            v[i] = static_cast<int>(i % 1000) + 1;
        return v;
    };
    auto descending = [](size_t n) {
        vector<int> v(n);
        for (size_t i = 0; i < n; ++i)
            v[i] = static_cast<int>((n - i - 1) % 1000) + 1;
        return v;
    };
    auto alternating = [](size_t n) {
        vector<int> v(n);
        for (size_t i = 0; i < n; ++i)
            v[i] = (i % 2 == 0 ? 1 : 1000);
        return v;
    };

    // Handwritten boundary and structural cases, all within source constraints.
    add("single_min", {1});
    add("single_max", {1000});
    add("pair_increasing", {1, 2});
    add("pair_decreasing", {1000, 1});
    add("pair_equal", {7, 7});
    add("triple_distinct", {1, 2, 3});
    add("triple_equal", {2, 2, 2});
    add("four_equal", {3, 3, 3, 3});
    add("five_equal", {5, 5, 5, 5, 5});
    add("six_increasing", ascending(6));
    add("seven_increasing", ascending(7));
    add("eight_decreasing", descending(8));
    add("nine_decreasing", descending(9));
    add("ten_min_max_alternation", alternating(10));
    add("even_palindrome", {1, 2, 3, 3, 2, 1});
    add("odd_palindrome", {1, 2, 3, 2, 1});
    add("repeated_prefix", {1, 1, 2, 3, 4, 5});
    add("repeated_suffix", {1, 2, 3, 4, 4, 4});
    add("mixed_boundary_values", {1, 1000, 500, 999, 2, 1000, 1});
    add("eleven_increasing", ascending(11));
    add("twelve_increasing", ascending(12));
    add("odd_31", ascending(31));
    add("even_32", descending(32));
    add("alternating_100", alternating(100));
    add("alternating_101", alternating(101));
    add("thousand_equal", repeating(1000, 19));
    add("thousand_one_equal", repeating(1001, 20));
    add("odd_4095_wrapped_increasing", ascending(4095));
    add("even_4096_wrapped_decreasing", descending(4096));
    add("maximum_50000_equal", repeating(50000, 1000));

    // Exactly 68 generated tests: small -> medium -> large -> near-limit.
    // All random choices, including sizes, use the deterministic seed 42.
    mt19937 rng(42);
    const vector<string> patterns = {"random",     "equal",       "rising",
                                     "falling",    "alternating", "short_period",
                                     "mostly_min", "mostly_max",  "blocks"};
    for (int k = 0; cases.size() < 100; ++k) {
        const size_t remainingIndex = static_cast<size_t>(k);
        string tier;
        int low, high;
        if (remainingIndex < 24) {
            tier = "small";
            low = 1;
            high = 40;
        } else if (remainingIndex < 46) {
            tier = "medium";
            low = 41;
            high = 600;
        } else if (remainingIndex < 58) {
            tier = "large";
            low = 601;
            high = 6000;
        } else if (remainingIndex < 64) {
            tier = "very_large";
            low = 6001;
            high = 20000;
        } else {
            tier = "near_limit";
            low = 20001;
            high = 50000;
        }
        const int n = uniform_int_distribution<int>(low, high)(rng);
        const int pattern = k % static_cast<int>(patterns.size());
        vector<int> values(static_cast<size_t>(n));
        const int equalValue = uniform_int_distribution<int>(1, 1000)(rng);
        for (int i = 0; i < n; ++i) {
            switch (pattern) {
            case 0:
                values[i] = uniform_int_distribution<int>(1, 1000)(rng);
                break;
            case 1:
                values[i] = equalValue;
                break;
            case 2:
                values[i] = i % 1000 + 1;
                break;
            case 3:
                values[i] = (n - i - 1) % 1000 + 1;
                break;
            case 4:
                values[i] = (i % 2 == 0 ? 1 : 1000);
                break;
            case 5:
                values[i] = i % 3 + 1;
                break;
            case 6:
                values[i] = (i % 23 == 0 ? 1000 : 1);
                break;
            case 7:
                values[i] = (i % 17 == 0 ? 1 : 1000);
                break;
            default:
                values[i] = (i / 13) % 2 ? 101 : 909;
                break;
            }
        }
        const string name = "generated_" + tier + "_" + patterns[pattern] + "_" + to_string(k + 1);
        add(name, std::move(values));
    }
    return cases;
}

// ===== REFERENCE (SPOILER — naive only) =====
// Switch to 0 to disable the reference/checking mode.
#define USE_REFERENCE 1
#if USE_REFERENCE
// SPOILER: Straightforward O(n)-extra-memory oracle, NOT the O(1)-space
// target approach. Used only on a separate copy of the input list.
void reorderListNaiveReference(ListNode* head) {
    vector<ListNode*> original;
    for (auto* p = head; p; p = p->next)
        original.push_back(p);
    vector<ListNode*> ordered;
    ordered.reserve(original.size());
    for (size_t i = 0; i < original.size(); ++i) {
        const size_t originalIndex = (i % 2 == 0) ? i / 2 : original.size() - 1 - i / 2;
        ordered.push_back(original[originalIndex]);
    }
    for (size_t i = 0; i < ordered.size(); ++i) {
        ordered[i]->next = i + 1 < ordered.size() ? ordered[i + 1] : nullptr;
    }
}

Expected makeExpected(const TestCase& test) {
    OwnedList reference = buildList(test.input);
    unordered_map<ListNode*, size_t> originalIndex;
    originalIndex.reserve(reference.allocated.size());
    for (size_t i = 0; i < reference.allocated.size(); ++i)
        originalIndex.emplace(reference.allocated[i], i);

    reorderListNaiveReference(reference.head);
    Expected expected;
    expected.values.reserve(test.input.size());
    expected.originalNodeIndices.reserve(test.input.size());
    for (auto* p = reference.head; p; p = p->next) {
        expected.values.push_back(p->val);
        expected.originalNodeIndices.push_back(originalIndex.at(p));
    }
    freeList(reference);
    // Official outputs come from LeetCode, not the generated oracle.
    if (!test.officialExpected.empty()) {
        if (test.officialExpected != expected.values) {
            cerr << "Reference contradicts official example: " << test.name << '\n';
            exit(2);
        }
        expected.values = test.officialExpected;
    }
    return expected;
}
#endif

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const vector<TestCase> cases = makeTests();
    if (cases.size() != 100) {
        cerr << "Harness error: expected exactly 100 tests, got " << cases.size() << '\n';
        return 2;
    }
#if !USE_REFERENCE
    cerr << "Reference disabled: set USE_REFERENCE to 1 to compute expected "
            "outputs for deterministic generated tests.\n";
    return 2;
#else
    Solution solution;
    size_t passed = 0;
    long long totalUs = 0;
    long long slowestUs = -1;
    size_t slowestIndex = 0;
    bool exceededTimeLimit = false;

    cout << "index | name | PASS/FAIL | elapsed_us | input_size\n";
    for (size_t testIndex = 0; testIndex < cases.size(); ++testIndex) {
        const TestCase& test = cases[testIndex];
        const Expected expected = makeExpected(test);
        OwnedList userList = buildList(test.input);

        const auto started = chrono::steady_clock::now();
        callUserSolution(solution, userList.head);
        const auto finished = chrono::steady_clock::now();
        const long long elapsedUs =
            chrono::duration_cast<chrono::microseconds>(finished - started).count();
        totalUs += elapsedUs;
        if (elapsedUs > slowestUs) {
            slowestUs = elapsedUs;
            slowestIndex = testIndex;
        }
        if (elapsedUs > TIME_LIMIT_US)
            exceededTimeLimit = true;

        const Observation actual = inspectList(userList.head, userList.allocated);
        string reason;
        const bool ok = validate(userList.allocated, test.input, expected, actual, reason);
        if (ok)
            ++passed;
        cout << (testIndex + 1) << " | " << test.name << " | " << (ok ? "PASS" : "FAIL") << " | "
             << elapsedUs << " us | " << test.input.size() << '\n';
        if (!ok) {
            cout << "  input:    " << formatValues(test.input) << '\n';
            cout << "  expected: " << formatValues(expected.values) << '\n';
            cout << "  actual:   " << formatValues(actual.values) << '\n';
            cout << "  reason:   " << reason << '\n';
        }
        freeList(userList);
    }

    cout << "\nSummary: " << passed << "/100 passed\n";
    cout << "Total solution time: " << totalUs << " us\n";
    cout << "Average solution time: " << fixed << setprecision(2)
         << static_cast<double>(totalUs) / cases.size() << " us\n";
    cout << "Slowest case: " << (slowestIndex + 1) << " | " << cases[slowestIndex].name << " | "
         << slowestUs << " us\n";
    if (exceededTimeLimit) {
        cout << "WARNING: At least one case exceeded TIME_LIMIT_US (" << TIME_LIMIT_US << " us).\n";
    }
    return passed == 100 ? 0 : 1;
#endif
}
