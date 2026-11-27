/*
LeetCode 2074 — Reverse Nodes in Even Length Groups (Medium)
https://leetcode.com/problems/reverse-nodes-in-even-length-groups/

Given a singly linked list, partition consecutive nodes into groups whose intended
sizes are 1, 2, 3, ...; the final group may be shorter. Reverse the *nodes*
within every group whose ACTUAL length is even. Return the resulting head.

Source constraints:
- 1 <= number of nodes <= 100000
- 0 <= Node.val <= 100000

Example:
Input: head = [5,2,6,3,9,1,7,3,8,4]
Output: [5,6,2,3,9,1,4,8,3,7]
Why: Groups have actual lengths 1, 2, 3, and 4; only the even groups reverse.

Target: O(n) time, O(1) auxiliary space (excluding test infrastructure).
Compile/run: g++ -std=c++17 -O2 -Wall -o sol 2074_reverse_nodes_in_even_length_groups.cpp && ./sol
The reference section is deliberately a spoiler; USE_REFERENCE=1 enables an
additional consistency check on the expected test results.
*/
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <sstream>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>
using namespace std;

#define USE_REFERENCE 1
constexpr long long TIME_LIMIT_US = 200000; // Per-case diagnostic threshold.

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    explicit ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* p) : val(x), next(p) {}
};

struct BuiltList {
    ListNode* head = nullptr;
    vector<ListNode*> nodes; // Retains ownership even if user code rewires links.
};

BuiltList buildList(const vector<int>& vals) {
    BuiltList result;
    result.nodes.reserve(vals.size());
    ListNode* tail = nullptr;
    for (int value : vals) {
        auto* node = new ListNode(value);
        result.nodes.push_back(node);
        if (tail) tail->next = node;
        else result.head = node;
        tail = node;
    }
    return result;
}

void freeList(BuiltList& list) {
    for (ListNode* p : list.nodes) delete p;
    list.nodes.clear();
    list.head = nullptr;
}

// ===== YOUR SOLUTION =====
class Solution {
public:
    ListNode* reverseEvenLengthGroups(ListNode* head) {
        ListNode dummy(0, head);
        ListNode* prevGroupTail = &dummy;
        int intendedLength = 1;

        while (prevGroupTail->next) {
            // Locate the group's end, counting only nodes that actually exist.
            ListNode* groupStart = prevGroupTail->next;
            ListNode* groupEnd = groupStart;
            int actualLength = 1;
            while (actualLength < intendedLength && groupEnd->next) {
                groupEnd = groupEnd->next;
                ++actualLength;
            }
            ListNode* nextGroupHead = groupEnd->next;

            if (actualLength % 2 == 0) {
                // Reverse exactly actualLength nodes. Starting prev at the
                // next group's head reconnects the new tail automatically.
                ListNode* prev = nextGroupHead;
                ListNode* curr = groupStart;
                for (int i = 0; i < actualLength; ++i) {
                    ListNode* next = curr->next;
                    curr->next = prev;
                    prev = curr;
                    curr = next;
                }
                prevGroupTail->next = prev;  // prev is the new group head.
                prevGroupTail = groupStart; // Old head is now the group tail.
            } else {
                prevGroupTail = groupEnd;   // Odd group remains unchanged.
            }
            ++intendedLength;
        }
        return dummy.next;
    }
};

// ===== TEST INFRA =====
struct TestCase {
    string name;
    vector<int> input;
    vector<int> expected;
};

struct Evaluation {
    bool passed = false;
    string actual;
    string detail;
};

string summarize(const vector<int>& data, size_t maxChars = 200) {
    ostringstream out;
    out << '[';
    for (size_t i = 0; i < data.size(); ++i) {
        if (i) out << ',';
        out << data[i];
        if (out.str().size() >= maxChars) {
            out << ",...";
            break;
        }
    }
    out << ']';
    string result = out.str();
    if (result.size() > maxChars) result = result.substr(0, maxChars - 3) + "...";
    return result;
}

string truncateText(const string& s, size_t limit = 200) {
    if (s.size() <= limit) return s;
    return s.substr(0, limit - 3) + "...";
}

Evaluation validate(const TestCase& test, ListNode* result, const BuiltList& original) {
    Evaluation check;
    const size_t n = original.nodes.size();
    unordered_set<ListNode*> permitted(original.nodes.begin(), original.nodes.end());
    unordered_set<ListNode*> visited;
    visited.reserve(n);
    vector<int> actual;
    actual.reserve(n);
    ListNode* ptr = result;
    while (ptr) {
        if (!permitted.count(ptr)) {
            check.detail = "The output contains a pointer that is not an original node.";
            break;
        }
        if (!visited.insert(ptr).second) {
            check.detail = "The output contains a cycle or repeats a node.";
            break;
        }
        actual.push_back(ptr->val);
        ptr = ptr->next;
        if (actual.size() > n) {
            check.detail = "The output contains too many nodes.";
            break;
        }
    }
    check.actual = summarize(actual);
    if (!check.detail.empty()) return check;
    if (actual.size() != n) {
        check.detail = "The output is missing one or more original nodes.";
        return check;
    }
    for (size_t i = 0; i < n; ++i) {
        if (original.nodes[i]->val != test.input[i]) {
            check.detail = "An original node's value was changed.";
            return check;
        }
    }
    check.passed = (actual == test.expected);
    if (!check.passed) check.detail = "Output order differs from expected.";
    return check;
}

// ===== TEST DATA =====
// Declared below because the generated cases derive expectations from the
// independent, array-based checker in the SPOILER section.
vector<TestCase> makeTests();

// ===== REFERENCE (SPOILER — naive only) =====
// Deliberately uses an auxiliary array and reverses ranges of values. This
// reference does not operate on a linked list.
vector<int> referenceNaive(const vector<int>& input) {
    vector<int> expected = input;
    size_t start = 0;
    size_t intended = 1;
    while (start < expected.size()) {
        const size_t count = min(intended, expected.size() - start);
        if ((count % 2) == 0) {
            reverse(expected.begin() + static_cast<ptrdiff_t>(start),
                    expected.begin() + static_cast<ptrdiff_t>(start + count));
        }
        start += count;
        ++intended;
    }
    return expected;
}

vector<TestCase> makeTests() {
    vector<TestCase> tests;
    tests.reserve(100);
    // All official examples, with the supplied expected outputs verbatim.
    tests.push_back({"official example 1", {5,2,6,3,9,1,7,3,8,4}, {5,6,2,3,9,1,4,8,3,7}});
    tests.push_back({"official example 2", {1,1,0,6}, {1,0,1,6}});
    tests.push_back({"official example 3", {1,1,0,6,5}, {1,0,1,5,6}});

    const vector<pair<string, vector<int>>> edgeCases = {
        {"single zero", {0}},
        {"single maximum", {100000}},
        {"two ascending", {0,1}},
        {"two descending", {9,2}},
        {"two identical", {7,7}},
        {"three ascending", {1,2,3}},
        {"three descending", {3,2,1}},
        {"four ascending", {0,1,2,3}},
        {"four alternating", {0,100000,0,100000}},
        {"five ascending", {1,2,3,4,5}},
        {"six ascending", {1,2,3,4,5,6}},
        {"seven ascending", {1,2,3,4,5,6,7}},
        {"eight ascending", {1,2,3,4,5,6,7,8}},
        {"nine ascending", {1,2,3,4,5,6,7,8,9}},
        {"ten descending", {10,9,8,7,6,5,4,3,2,1}},
        {"eleven ascending", {1,2,3,4,5,6,7,8,9,10,11}},
        {"twelve ascending", {1,2,3,4,5,6,7,8,9,10,11,12}},
        {"thirteen ascending", {1,2,3,4,5,6,7,8,9,10,11,12,13}},
        {"fourteen ascending", {1,2,3,4,5,6,7,8,9,10,11,12,13,14}},
        {"fifteen ascending", {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15}},
        {"sixteen ascending", {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16}},
        {"seventeen ascending", {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17}},
        {"repeated blocks", {4,4,4,1,1,1,2,2,2,3,3,3}},
        {"alternating extremes", {100000,0,100000,0,100000,0,100000,0,100000,0,100000}},
        {"all equal seventeen", vector<int>(17, 6)},
        {"all zero twenty", vector<int>(20, 0)},
        {"all max twenty", vector<int>(20, 100000)},
        {"palindrome", {1,2,3,4,5,4,3,2,1}},
        {"strictly increasing thirty", vector<int>(30)},
        {"strictly increasing fifty-five", vector<int>(55)},
    };
    for (const auto& item : edgeCases) {
        vector<int> values = item.second;
        if (item.first == "strictly increasing thirty" ||
            item.first == "strictly increasing fifty-five") {
            iota(values.begin(), values.end(), 0);
        }
        tests.push_back({item.first, values, referenceNaive(values)});
    }

    mt19937 rng(42);
    const int remaining = 100 - static_cast<int>(tests.size());
    for (int index = 0; index < remaining; ++index) {
        int n = 1;
        if (index < 25) n = uniform_int_distribution<int>(1, 40)(rng);
        else if (index < 45) n = uniform_int_distribution<int>(41, 500)(rng);
        else if (index < remaining - 5) n = uniform_int_distribution<int>(501, 5000)(rng);
        else {
            static const int largeSizes[5] = {10000, 25000, 49999, 75000, 100000};
            n = largeSizes[index - (remaining - 5)];
        }
        vector<int> values(static_cast<size_t>(n));
        const int pattern = index % 7;
        for (int j = 0; j < n; ++j) {
            if (pattern == 0) values[static_cast<size_t>(j)] = uniform_int_distribution<int>(0, 100000)(rng);
            else if (pattern == 1) values[static_cast<size_t>(j)] = uniform_int_distribution<int>(0, 4)(rng);
            else if (pattern == 2) values[static_cast<size_t>(j)] = j % 100001;
            else if (pattern == 3) values[static_cast<size_t>(j)] = (n - 1 - j) % 100001;
            else if (pattern == 4) values[static_cast<size_t>(j)] = (j % 2) ? 0 : 100000;
            else if (pattern == 5) values[static_cast<size_t>(j)] = 42;
            else values[static_cast<size_t>(j)] = (j / 7) % 100001;
        }
        ostringstream name;
        name << "generated " << (index + 1) << " n=" << n << " pattern=" << pattern;
        tests.push_back({name.str(), values, referenceNaive(values)});
    }
    return tests;
}

int main() {
    const auto tests = makeTests();
    if (tests.size() != 100) {
        cerr << "ERROR: expected exactly 100 tests, created " << tests.size() << '\n';
        return 1;
    }
    Solution solution;
    int passed = 0;
    long long totalUs = 0;
    long long slowestUs = -1;
    size_t slowestIndex = 0;
    bool slowWarning = false;
    for (size_t i = 0; i < tests.size(); ++i) {
        const TestCase& test = tests[i];
#if USE_REFERENCE
        if (referenceNaive(test.input) != test.expected) {
            cerr << "ERROR: reference disagrees with expected for " << test.name << '\n';
            return 1;
        }
#endif
        BuiltList list = buildList(test.input);
        const auto begin = chrono::steady_clock::now();
        ListNode* returnedHead = solution.reverseEvenLengthGroups(list.head);
        const auto end = chrono::steady_clock::now();
        const long long elapsed = chrono::duration_cast<chrono::microseconds>(end - begin).count();
        Evaluation result = validate(test, returnedHead, list);
        cout << setw(3) << (i + 1) << " | " << test.name << " | "
             << (result.passed ? "PASS" : "FAIL") << " | " << elapsed
             << " us | n=" << test.input.size() << '\n';
        if (!result.passed) {
            cout << "    input:    " << summarize(test.input) << '\n'
                 << "    expected: " << summarize(test.expected) << '\n'
                 << "    actual:   " << truncateText(result.actual) << '\n';
            if (!result.detail.empty()) cout << "    reason:   " << result.detail << '\n';
        } else {
            ++passed;
        }
        if (elapsed > TIME_LIMIT_US) slowWarning = true;
        if (elapsed > slowestUs) {
            slowestUs = elapsed;
            slowestIndex = i;
        }
        totalUs += elapsed;
        freeList(list);
    }
    cout << "\nSummary: " << passed << "/100 passed"
         << " | total " << totalUs << " us"
         << " | average " << fixed << setprecision(2) << (static_cast<double>(totalUs) / 100.0) << " us"
         << " | slowest #" << (slowestIndex + 1) << " (" << tests[slowestIndex].name
         << ") " << slowestUs << " us\n";
    if (slowWarning) cout << "WARNING: one or more cases exceeded TIME_LIMIT_US=" << TIME_LIMIT_US << "\n";
    return (passed == 100) ? 0 : 1;
}
