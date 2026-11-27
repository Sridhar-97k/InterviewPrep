/*
 * LeetCode 1019 - Next Greater Node In Linked List
 * https://leetcode.com/problems/next-greater-node-in-linked-list/
 *
 * For each node, return the first strictly larger value appearing later in the
 * list, or 0 when no such node exists.
 *
 * Example:
 *   Input: head = [2,1,5]
 *   Output: [5,5,0]
 *   Why: Value 5 is the next larger value for 2 and 1; nothing follows 5.
 */

#include <iostream>
#include <stack>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct ListNode {
    int val;
    ListNode* next;

    ListNode() : val(0), next(nullptr) {}
    explicit ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* nextNode) : val(x), next(nextNode) {}
};

class Solution {
public:
    vector<int> nextLargerNodes(ListNode* head) {
        vector<int> answer;
        auto trav = head;
        int i = 0;
        stack<pair<ListNode*, int>> st;
        while (trav) {
            answer.push_back(0);
            while (!st.empty() && st.top().first->val < trav->val) {
                int index = st.top().second;
                answer[index] = trav->val;
                st.pop();
            }
            st.push(std::make_pair(trav, i++));
            trav = trav->next;
        }
        return answer;
    }
};

struct TestCase {
    vector<int> input;
    vector<int> expected;
    string description;
};

static ListNode* buildList(const vector<int>& values) {
    ListNode dummy;
    ListNode* tail = &dummy;

    for (int value : values) {
        tail->next = new ListNode(value);
        tail = tail->next;
    }
    return dummy.next;
}

static void deleteList(ListNode* head) {
    while (head) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}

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
        {{2, 1, 5}, {5, 5, 0}, "LeetCode example 1"},
        {{2, 7, 4, 3, 5}, {7, 0, 5, 5, 0}, "LeetCode example 2"},
        {{1}, {0}, "single node"},
        {{1, 2, 3, 4}, {2, 3, 4, 0}, "strictly increasing"},
        {{4, 3, 2, 1}, {0, 0, 0, 0}, "strictly decreasing"},
        {{2, 2, 2}, {0, 0, 0}, "equal values are not larger"},
        {{5, 1, 2, 3, 4}, {0, 2, 3, 4, 0}, "largest value appears first"},
        {{1, 7, 5, 1, 9, 2, 5, 1}, {7, 9, 9, 9, 0, 5, 0, 0},
         "mixed values"},
    };

    int passed = 0;
    for (size_t i = 0; i < testCases.size(); ++i) {
        ListNode* head = buildList(testCases[i].input);
        Solution solution;
        const vector<int> actual = solution.nextLargerNodes(head);
        const bool success = actual == testCases[i].expected;

        cout << (success ? "PASS" : "FAIL")
             << " | test " << i + 1
             << " | " << testCases[i].description
             << " | input=" << vectorToString(testCases[i].input)
             << " | expected=" << vectorToString(testCases[i].expected)
             << " | actual=" << vectorToString(actual) << '\n';

        if (success)
            ++passed;
        deleteList(head);
    }

    cout << "\n" << passed << "/" << testCases.size() << " tests passed\n";
    return passed == static_cast<int>(testCases.size()) ? 0 : 1;
}
