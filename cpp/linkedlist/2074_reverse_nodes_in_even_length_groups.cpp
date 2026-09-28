/*
LeetCode 2074 — Reverse Nodes in Even Length Groups
https://leetcode.com/problems/reverse-nodes-in-even-length-groups/
Difficulty: Medium

Problem:
Given the head of a singly linked list, assign nodes sequentially to non-empty
groups whose intended lengths are 1, 2, 3, 4, ... . The final group may contain
fewer nodes than its intended length. Reverse every group whose ACTUAL length is
even, and return the resulting head.

Source constraints:
- 1 <= number of nodes <= 100000
- 0 <= Node.val <= 100000

Target: O(n) time / O(1) extra space

Compile/run:
g++ -std=c++17 -O2 -Wall -o sol 2074_reverse_nodes_in_even_length_groups.cpp && ./sol

Reference mode:
Change USE_REFERENCE from 0 to 1 to run the deliberately non-optimal vector-based
reference instead of YOUR SOLUTION. Leave it at 0 while practicing.
*/

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

#define USE_REFERENCE 0

static constexpr long long TIME_LIMIT_US = 250000;

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

ListNode* buildList(const vector<int>& values) {
    ListNode dummy;
    ListNode* tail = &dummy;
    for (int x : values) {
        tail->next = new ListNode(x);
        tail = tail->next;
    }
    return dummy.next;
}

vector<int> serializeList(ListNode* head) {
    vector<int> values;
    for (ListNode* p = head; p; p = p->next) {
        values.push_back(p->val);
    }
    return values;
}

void freeList(ListNode* head) {
    while (head) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}

// ===== YOUR SOLUTION =====

class Solution {
public:
    ListNode* reverseEvenLengthGroups(ListNode* head) {
        // TODO: implement
        return head;
    }
};

// ===== TEST INFRA =====

struct TestCase {
    string name;
    vector<int> input;
    vector<int> expected;
};

string vectorToString(const vector<int>& v, size_t maxChars = 200) {
    ostringstream out;
    out << '[';
    for (size_t i = 0; i < v.size(); ++i) {
        if (i) out << ',';
        out << v[i];
        if (static_cast<size_t>(out.tellp()) > maxChars) {
            out << ",... (" << v.size() << " values)";
            break;
        }
    }
    out << ']';
    return out.str();
}

bool equalVectors(const vector<int>& a, const vector<int>& b) {
    return a == b;
}

// ===== TEST DATA =====

// ===== REFERENCE (SPOILER — naive only) =====
//
// This intentionally avoids pointer-based linked-list group reversal.
// It copies the entire list into a vector, reverses qualifying vector slices,
// then builds a brand-new linked list. This is only for expected-output
// generation / harness verification and uses O(n) auxiliary memory.

vector<int> referenceVector(vector<int> values) {
    size_t start = 0;
    size_t intendedGroupSize = 1;

    while (start < values.size()) {
        const size_t remaining = values.size() - start;
        const size_t actualLength = min(intendedGroupSize, remaining);

        if (actualLength % 2 == 0) {
            size_t left = start;
            size_t right = start + actualLength - 1;
            while (left < right) {
                swap(values[left], values[right]);
                ++left;
                --right;
            }
        }

        start += actualLength;
        ++intendedGroupSize;
    }

    return values;
}

ListNode* referenceSolution(ListNode* head) {
    vector<int> values = serializeList(head);
    vector<int> answer = referenceVector(values);
    return buildList(answer);
}

void addGeneratedCase(vector<TestCase>& tests,
                      const string& name,
                      vector<int> input) {
    tests.push_back({name, input, referenceVector(input)});
}

vector<TestCase> buildTests() {
    vector<TestCase> tests;
    tests.reserve(100);

    // Official examples — verbatim.
    tests.push_back({
        "official example 1",
        {5, 2, 6, 3, 9, 1, 7, 3, 8, 4},
        {5, 6, 2, 3, 9, 1, 4, 8, 3, 7}
    });
    tests.push_back({
        "official example 2",
        {1, 1, 0, 6},
        {1, 0, 1, 6}
    });
    tests.push_back({
        "official example 3",
        {1, 1, 0, 6, 5},
        {1, 0, 1, 5, 6}
    });

    // Handwritten edge / structure cases.
    addGeneratedCase(tests, "single node zero", {0});
    addGeneratedCase(tests, "single node max value", {100000});
    addGeneratedCase(tests, "two nodes", {1, 2});
    addGeneratedCase(tests, "three nodes exact groups 1+2", {1, 2, 3});
    addGeneratedCase(tests, "four nodes final length one", {1, 2, 3, 4});
    addGeneratedCase(tests, "five nodes final length two even", {1, 2, 3, 4, 5});
    addGeneratedCase(tests, "six nodes exact groups 1+2+3", {1, 2, 3, 4, 5, 6});
    addGeneratedCase(tests, "seven nodes final length one", {1, 2, 3, 4, 5, 6, 7});
    addGeneratedCase(tests, "eight nodes final length two even", {1, 2, 3, 4, 5, 6, 7, 8});
    addGeneratedCase(tests, "nine nodes final length three odd", {1, 2, 3, 4, 5, 6, 7, 8, 9});
    addGeneratedCase(tests, "ten nodes exact through group four", {1,2,3,4,5,6,7,8,9,10});
    addGeneratedCase(tests, "all zeros length ten", vector<int>(10, 0));
    addGeneratedCase(tests, "all equal length fifteen", vector<int>(15, 7));
    addGeneratedCase(tests, "all max values length twenty", vector<int>(20, 100000));
    addGeneratedCase(tests, "alternating zero max", {0,100000,0,100000,0,100000,0,100000,0,100000,0});
    addGeneratedCase(tests, "duplicates around boundaries", {5,1,1,2,2,2,3,3,3,3,4,4,4,4,4});
    addGeneratedCase(tests, "strictly increasing length twenty one",
                     {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20});
    addGeneratedCase(tests, "strictly decreasing length twenty one",
                     {20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1,0});
    addGeneratedCase(tests, "palindromic values",
                     {1,2,3,4,5,6,7,6,5,4,3,2,1});
    addGeneratedCase(tests, "repeated pairs",
                     {1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8});
    addGeneratedCase(tests, "sawtooth",
                     {0,5,1,4,2,3,0,5,1,4,2,3,0,5,1,4,2,3});
    addGeneratedCase(tests, "group boundary total 15",
                     {10,20,30,40,50,60,70,80,90,100,110,120,130,140,150});
    addGeneratedCase(tests, "group boundary total 21",
                     {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21});
    addGeneratedCase(tests, "one past triangular boundary 21",
                     {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22});
    addGeneratedCase(tests, "two past triangular boundary 21",
                     {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23});
    addGeneratedCase(tests, "five past triangular boundary 21",
                     {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26});

    // 27 handwritten tests total so far (3 official + 24 additional).
    // Deterministic generated tests use mt19937(42).
    mt19937 rng(42);
    uniform_int_distribution<int> valDist(0, 100000);

    // Small random: 30 cases.
    for (int caseNo = 0; caseNo < 30; ++caseNo) {
        const int n = 1 + static_cast<int>(rng() % 40);
        vector<int> input(n);
        for (int& x : input) x = valDist(rng);
        addGeneratedCase(tests,
                         "random small " + to_string(caseNo + 1) + " n=" + to_string(n),
                         move(input));
    }

    // Medium random: 25 cases.
    for (int caseNo = 0; caseNo < 25; ++caseNo) {
        const int n = 100 + static_cast<int>(rng() % 1901); // [100, 2000]
        vector<int> input(n);
        for (int& x : input) x = valDist(rng);
        addGeneratedCase(tests,
                         "random medium " + to_string(caseNo + 1) + " n=" + to_string(n),
                         move(input));
    }

    // Structured generated: 10 cases.
    for (int caseNo = 0; caseNo < 10; ++caseNo) {
        const int n = 2500 + caseNo * 300;
        vector<int> input;
        input.reserve(n);
        for (int i = 0; i < n; ++i) {
            int x;
            switch (caseNo % 4) {
                case 0: x = i % 17; break;
                case 1: x = (n - i) % 100001; break;
                case 2: x = (i % 2 == 0) ? 0 : 100000; break;
                default: x = static_cast<int>((1LL * i * i + 97LL * i + 13) % 100001); break;
            }
            input.push_back(x);
        }
        addGeneratedCase(tests,
                         "structured large " + to_string(caseNo + 1) + " n=" + to_string(n),
                         move(input));
    }

    // A few large / near-limit cases: 6 cases.
    const vector<int> largeSizes = {10000, 25000, 50000, 75000, 99999, 100000};
    for (size_t caseNo = 0; caseNo < largeSizes.size(); ++caseNo) {
        const int n = largeSizes[caseNo];
        vector<int> input(n);
        if (caseNo == 0) {
            for (int i = 0; i < n; ++i) input[i] = i % 100001;
        } else if (caseNo == 1) {
            for (int i = 0; i < n; ++i) input[i] = (n - i) % 100001;
        } else if (caseNo == 2) {
            for (int i = 0; i < n; ++i) input[i] = (i % 3 == 0) ? 100000 : 0;
        } else {
            for (int& x : input) x = valDist(rng);
        }
        addGeneratedCase(tests,
                         "near limit " + to_string(caseNo + 1) + " n=" + to_string(n),
                         move(input));
    }

    // 29 + 30 + 25 + 10 + 6 = exactly 100.
    if (tests.size() != 100) {
        cerr << "INTERNAL HARNESS ERROR: expected 100 tests, built "
             << tests.size() << '\n';
        exit(2);
    }

    return tests;
}

vector<int> runCandidate(const vector<int>& input) {
    ListNode* head = buildList(input);

#if USE_REFERENCE
    ListNode* result = referenceSolution(head);
    // referenceSolution creates a new list and leaves the input list unchanged.
    freeList(head);
    vector<int> actual = serializeList(result);
    freeList(result);
    return actual;
#else
    Solution solution;
    ListNode* result = solution.reverseEvenLengthGroups(head);
    vector<int> actual = serializeList(result);
    freeList(result);
    return actual;
#endif
}

int main() {
    const vector<TestCase> tests = buildTests();

    int passed = 0;
    long long totalUs = 0;
    long long slowestUs = -1;
    size_t slowestIndex = 0;
    bool exceededTimeLimit = false;

    for (size_t i = 0; i < tests.size(); ++i) {
        const TestCase& tc = tests[i];

        const auto begin = chrono::steady_clock::now();
        const vector<int> actual = runCandidate(tc.input);
        const auto end = chrono::steady_clock::now();

        const long long elapsedUs =
            chrono::duration_cast<chrono::microseconds>(end - begin).count();

        const bool ok = equalVectors(actual, tc.expected);
        if (ok) ++passed;

        totalUs += elapsedUs;
        if (elapsedUs > slowestUs) {
            slowestUs = elapsedUs;
            slowestIndex = i;
        }
        if (elapsedUs > TIME_LIMIT_US) {
            exceededTimeLimit = true;
        }

        cout << setw(3) << (i + 1) << " | "
             << tc.name << " | "
             << (ok ? "PASS" : "FAIL") << " | "
             << elapsedUs << " us | "
             << "n=" << tc.input.size() << '\n';

        if (!ok) {
            cout << "    input:    " << vectorToString(tc.input) << '\n';
            cout << "    expected: " << vectorToString(tc.expected) << '\n';
            cout << "    actual:   " << vectorToString(actual) << '\n';
        }
    }

    const double averageUs =
        tests.empty() ? 0.0 : static_cast<double>(totalUs) / tests.size();

    cout << "\n===== SUMMARY =====\n";
    cout << "passed: " << passed << "/100\n";
    cout << "total time: " << totalUs << " us\n";
    cout << fixed << setprecision(2)
         << "average time: " << averageUs << " us\n";
    cout << "slowest case: " << (slowestIndex + 1)
         << " | " << tests[slowestIndex].name
         << " | " << slowestUs << " us\n";

    if (exceededTimeLimit) {
        cout << "WARNING: at least one case exceeded TIME_LIMIT_US="
             << TIME_LIMIT_US << " us\n";
    }

    return passed == 100 ? 0 : 1;
}
