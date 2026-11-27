/*
LeetCode 355 — Design Twitter
URL: https://leetcode.com/problems/design-twitter/
Difficulty: Medium

Problem:
Design a simplified Twitter where users can post tweets, follow/unfollow other users,
and retrieve up to the 10 most recent tweet IDs posted by themselves or users they follow,
ordered from most recent to least recent.

Exact source constraints:
- 1 <= userId, followerId, followeeId <= 500
- 0 <= tweetId <= 10^4
- All tweet IDs are unique.
- At most 3 * 10^4 calls will be made to postTweet, getNewsFeed, follow, and unfollow.
- A user cannot follow themself.

Example:
Input: postTweet(1,5), getNewsFeed(1), follow(1,2), postTweet(2,6),
       getNewsFeed(1), unfollow(1,2), getNewsFeed(1)
Output feeds: [5], [6,5], [5]
Why: Following user 2 adds their newer tweet to user 1's feed; unfollowing removes it.

Target: post/follow/unfollow O(1) average; getNewsFeed O((F + 10) log F), where F is followed users;
        space O(total tweets + follow relationships).

Compile/run:
g++ -std=c++17 -O2 -Wall -o sol 0355_design_twitter.cpp && ./sol
*/

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <memory>
#include <optional>
#include <random>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

#define USE_REFERENCE 1
static constexpr long long TIME_LIMIT_US = 500000;

// ===== YOUR SOLUTION =====
class Twitter {
public:
    Twitter() {
        // TODO: implement
    }

    void postTweet(int userId, int tweetId) {
        // TODO: implement
    }

    vector<int> getNewsFeed(int userId) {
        // TODO: implement
        return {};
    }

    void follow(int followerId, int followeeId) {
        // TODO: implement
    }

    void unfollow(int followerId, int followeeId) {
        // TODO: implement
    }
};

// ===== TEST INFRA =====
struct Operation {
    string name;
    vector<int> args;
};

using Output = optional<vector<int>>;

struct TestCase {
    string name;
    vector<Operation> ops;
    optional<vector<Output>> statedExpected;
};

static string vectorToString(const vector<int>& values) {
    ostringstream out;
    out << '[';
    for (size_t i = 0; i < values.size(); ++i) {
        if (i) out << ',';
        out << values[i];
    }
    out << ']';
    return out.str();
}

static string outputsToString(const vector<Output>& outputs) {
    ostringstream out;
    out << '[';
    for (size_t i = 0; i < outputs.size(); ++i) {
        if (i) out << ',';
        if (!outputs[i].has_value()) out << "null";
        else out << vectorToString(*outputs[i]);
    }
    out << ']';
    return out.str();
}

static string argsToString(const vector<int>& args) {
    return vectorToString(args);
}

static string testInputToString(const TestCase& tc) {
    ostringstream out;
    out << "ops=[";
    for (size_t i = 0; i < tc.ops.size(); ++i) {
        if (i) out << ',';
        out << '"' << tc.ops[i].name << '"';
    }
    out << "] args=[";
    for (size_t i = 0; i < tc.ops.size(); ++i) {
        if (i) out << ',';
        out << argsToString(tc.ops[i].args);
    }
    out << ']';
    return out.str();
}

static string truncateString(const string& s, size_t limit = 200) {
    if (s.size() <= limit) return s;
    return s.substr(0, limit) + "...";
}

template <typename System>
static vector<Output> runCase(const TestCase& tc) {
    vector<Output> outputs;
    outputs.reserve(tc.ops.size());
    unique_ptr<System> system;

    for (const auto& op : tc.ops) {
        if (op.name == "Twitter") {
            system = make_unique<System>();
            outputs.push_back(nullopt);
        } else if (op.name == "postTweet") {
            system->postTweet(op.args[0], op.args[1]);
            outputs.push_back(nullopt);
        } else if (op.name == "getNewsFeed") {
            outputs.push_back(system->getNewsFeed(op.args[0]));
        } else if (op.name == "follow") {
            system->follow(op.args[0], op.args[1]);
            outputs.push_back(nullopt);
        } else if (op.name == "unfollow") {
            system->unfollow(op.args[0], op.args[1]);
            outputs.push_back(nullopt);
        }
    }

    return outputs;
}

static bool equalOutputs(const vector<Output>& a, const vector<Output>& b) {
    return a == b;
}

static Operation op(string name, initializer_list<int> args = {}) {
    return Operation{move(name), vector<int>(args)};
}

// ===== TEST DATA =====
static TestCase makeOfficialExample() {
    TestCase tc;
    tc.name = "official_example_1";
    tc.ops = {
        op("Twitter"),
        op("postTweet", {1, 5}),
        op("getNewsFeed", {1}),
        op("follow", {1, 2}),
        op("postTweet", {2, 6}),
        op("getNewsFeed", {1}),
        op("unfollow", {1, 2}),
        op("getNewsFeed", {1})
    };
    tc.statedExpected = vector<Output>{
        nullopt, nullopt, vector<int>{5}, nullopt,
        nullopt, vector<int>{6, 5}, nullopt, vector<int>{5}
    };
    return tc;
}

static vector<TestCase> makeHandwrittenCases() {
    vector<TestCase> tests;

    tests.push_back({"empty_feed", {op("Twitter"), op("getNewsFeed", {1})}, nullopt});
    tests.push_back({"single_own_tweet", {op("Twitter"), op("postTweet", {1, 42}), op("getNewsFeed", {1})}, nullopt});

    {
        vector<Operation> ops{op("Twitter")};
        for (int id = 1; id <= 12; ++id) ops.push_back(op("postTweet", {1, id}));
        ops.push_back(op("getNewsFeed", {1}));
        tests.push_back({"own_feed_truncates_to_10", move(ops), nullopt});
    }

    tests.push_back({"follow_reveals_older_tweet", {
        op("Twitter"), op("postTweet", {2, 10}), op("follow", {1, 2}), op("getNewsFeed", {1})
    }, nullopt});

    tests.push_back({"unfollow_hides_tweets", {
        op("Twitter"), op("follow", {1, 2}), op("postTweet", {2, 10}),
        op("unfollow", {1, 2}), op("getNewsFeed", {1})
    }, nullopt});

    tests.push_back({"repeated_follow_is_idempotent", {
        op("Twitter"), op("follow", {1, 2}), op("follow", {1, 2}),
        op("postTweet", {2, 77}), op("getNewsFeed", {1})
    }, nullopt});

    tests.push_back({"repeated_unfollow_is_safe", {
        op("Twitter"), op("follow", {1, 2}), op("unfollow", {1, 2}),
        op("unfollow", {1, 2}), op("getNewsFeed", {1})
    }, nullopt});

    tests.push_back({"two_followees_interleaved", {
        op("Twitter"), op("follow", {1, 2}), op("follow", {1, 3}),
        op("postTweet", {2, 100}), op("postTweet", {3, 101}),
        op("postTweet", {2, 102}), op("getNewsFeed", {1})
    }, nullopt});

    tests.push_back({"minimum_tweet_id_zero", {
        op("Twitter"), op("postTweet", {1, 0}), op("getNewsFeed", {1})
    }, nullopt});

    tests.push_back({"maximum_ids", {
        op("Twitter"), op("postTweet", {500, 10000}), op("getNewsFeed", {500})
    }, nullopt});

    tests.push_back({"boundary_users_follow", {
        op("Twitter"), op("follow", {500, 1}), op("postTweet", {1, 9999}), op("getNewsFeed", {500})
    }, nullopt});

    tests.push_back({"alternating_follow_unfollow", {
        op("Twitter"), op("postTweet", {2, 1}), op("follow", {1, 2}), op("getNewsFeed", {1}),
        op("unfollow", {1, 2}), op("getNewsFeed", {1}), op("follow", {1, 2}), op("getNewsFeed", {1})
    }, nullopt});

    tests.push_back({"own_and_followee_tweets_merge", {
        op("Twitter"), op("postTweet", {1, 1}), op("follow", {1, 2}),
        op("postTweet", {2, 2}), op("postTweet", {1, 3}), op("getNewsFeed", {1})
    }, nullopt});

    {
        vector<Operation> ops{op("Twitter")};
        for (int id = 1; id <= 10; ++id) ops.push_back(op("postTweet", {1, id}));
        ops.push_back(op("getNewsFeed", {1}));
        tests.push_back({"exactly_10_tweets", move(ops), nullopt});
    }

    {
        vector<Operation> ops{op("Twitter")};
        for (int id = 1; id <= 11; ++id) ops.push_back(op("postTweet", {1, id}));
        ops.push_back(op("getNewsFeed", {1}));
        tests.push_back({"eleven_tweets_drop_oldest", move(ops), nullopt});
    }

    tests.push_back({"unfollowed_users_never_visible", {
        op("Twitter"), op("postTweet", {1, 1}), op("postTweet", {2, 2}),
        op("postTweet", {3, 3}), op("getNewsFeed", {1})
    }, nullopt});

    {
        vector<Operation> ops{op("Twitter")};
        for (int id = 1; id <= 15; ++id) ops.push_back(op("postTweet", {2, id}));
        ops.push_back(op("follow", {1, 2}));
        ops.push_back(op("getNewsFeed", {1}));
        tests.push_back({"follow_after_many_existing_tweets", move(ops), nullopt});
    }

    tests.push_back({"refollow_restores_history", {
        op("Twitter"), op("postTweet", {2, 10}), op("follow", {1, 2}), op("unfollow", {1, 2}),
        op("postTweet", {2, 11}), op("follow", {1, 2}), op("getNewsFeed", {1})
    }, nullopt});

    tests.push_back({"empty_after_unfollow_without_own_tweets", {
        op("Twitter"), op("follow", {1, 2}), op("postTweet", {2, 8}),
        op("unfollow", {1, 2}), op("getNewsFeed", {1})
    }, nullopt});

    {
        vector<Operation> ops{op("Twitter")};
        int tweetId = 100;
        for (int user = 2; user <= 15; ++user) {
            ops.push_back(op("follow", {1, user}));
            ops.push_back(op("postTweet", {user, tweetId++}));
        }
        ops.push_back(op("getNewsFeed", {1}));
        tests.push_back({"many_followees_feed_limit", move(ops), nullopt});
    }

    {
        vector<Operation> ops{op("Twitter"), op("follow", {1, 2})};
        for (int id = 200; id < 225; ++id) ops.push_back(op("postTweet", {2, id}));
        ops.push_back(op("getNewsFeed", {1}));
        tests.push_back({"one_followee_many_tweets", move(ops), nullopt});
    }

    tests.push_back({"relationship_changes_do_not_remove_own_tweets", {
        op("Twitter"), op("postTweet", {1, 1}), op("follow", {1, 2}), op("postTweet", {2, 2}),
        op("unfollow", {1, 2}), op("postTweet", {1, 3}), op("getNewsFeed", {1})
    }, nullopt});

    tests.push_back({"unfollow_non_followee_noop", {
        op("Twitter"), op("postTweet", {1, 5}), op("unfollow", {1, 2}), op("getNewsFeed", {1})
    }, nullopt});

    tests.push_back({"opposite_boundary_follow", {
        op("Twitter"), op("follow", {1, 500}), op("postTweet", {500, 9999}),
        op("postTweet", {1, 10000}), op("getNewsFeed", {1})
    }, nullopt});

    return tests;
}

static TestCase makeGeneratedCase(int serial, mt19937& rng) {
    int methodCalls;
    string scale;
    if (serial <= 30) {
        methodCalls = 10 + serial * 2;
        scale = "small";
    } else if (serial <= 65) {
        methodCalls = 100 + (serial - 30) * 12;
        scale = "medium";
    } else if (serial <= 72) {
        methodCalls = 1000 + (serial - 65) * 600;
        scale = "large";
    } else if (serial == 73) {
        methodCalls = 10000;
        scale = "near_limit";
    } else if (serial == 74) {
        methodCalls = 20000;
        scale = "near_limit";
    } else {
        methodCalls = 30000;
        scale = "max_limit";
    }

    const int userLimit = (serial <= 20 ? 8 : (serial <= 55 ? 60 : 500));
    uniform_int_distribution<int> userDist(1, userLimit);
    uniform_int_distribution<int> actionDist(0, 99);

    vector<Operation> ops;
    ops.reserve(static_cast<size_t>(methodCalls) + 1);
    ops.push_back(op("Twitter"));

    int nextTweetId = 0;
    for (int i = 0; i < methodCalls; ++i) {
        int action = actionDist(rng);

        if (action < 34 && nextTweetId <= 10000) {
            int user = userDist(rng);
            ops.push_back(op("postTweet", {user, nextTweetId++}));
        } else if (action < 46) {
            int user = userDist(rng);
            ops.push_back(op("getNewsFeed", {user}));
        } else {
            int follower = userDist(rng);
            int followee = userDist(rng);
            if (followee == follower) {
                followee = (followee % userLimit) + 1;
            }
            if (action < 75) ops.push_back(op("follow", {follower, followee}));
            else ops.push_back(op("unfollow", {follower, followee}));
        }
    }

    ostringstream name;
    name << "generated_" << scale << '_' << setw(2) << setfill('0') << serial;
    return TestCase{name.str(), move(ops), nullopt};
}

static vector<TestCase> buildTests() {
    vector<TestCase> tests;
    tests.reserve(100);
    tests.push_back(makeOfficialExample());

    auto handwritten = makeHandwrittenCases();
    for (auto& tc : handwritten) tests.push_back(move(tc));

    mt19937 rng(42);
    int serial = 1;
    while (tests.size() < 100) {
        tests.push_back(makeGeneratedCase(serial++, rng));
    }

    if (tests.size() != 100) {
        cerr << "Internal error: expected exactly 100 tests, got " << tests.size() << '\n';
        exit(2);
    }
    return tests;
}

// ===== REFERENCE (SPOILER — naive only) =====
#if USE_REFERENCE
class ReferenceTwitter {
    struct Tweet {
        int userId;
        int tweetId;
    };

    vector<Tweet> tweets;
    unordered_map<int, unordered_set<int>> follows;

public:
    ReferenceTwitter() = default;

    void postTweet(int userId, int tweetId) {
        tweets.push_back({userId, tweetId});
    }

    vector<int> getNewsFeed(int userId) {
        vector<int> feed;
        feed.reserve(10);

        for (auto it = tweets.rbegin(); it != tweets.rend() && feed.size() < 10; ++it) {
            if (it->userId == userId || follows[userId].count(it->userId)) {
                feed.push_back(it->tweetId);
            }
        }
        return feed;
    }

    void follow(int followerId, int followeeId) {
        follows[followerId].insert(followeeId);
    }

    void unfollow(int followerId, int followeeId) {
        auto it = follows.find(followerId);
        if (it != follows.end()) it->second.erase(followeeId);
    }
};
#endif

int main() {
    vector<TestCase> tests = buildTests();

    int passed = 0;
    long long totalUs = 0;
    long long slowestUs = -1;
    size_t slowestIndex = 0;
    bool warned = false;

    for (size_t i = 0; i < tests.size(); ++i) {
        const TestCase& tc = tests[i];

        vector<Output> expected;
        if (tc.statedExpected.has_value()) {
            expected = *tc.statedExpected;
        } else {
#if USE_REFERENCE
            expected = runCase<ReferenceTwitter>(tc);
#else
            cerr << "Reference disabled, but test '" << tc.name << "' has no stated expected output.\n";
            return 2;
#endif
        }

        const auto start = chrono::steady_clock::now();
        vector<Output> actual = runCase<Twitter>(tc);
        const auto end = chrono::steady_clock::now();
        const long long elapsedUs = chrono::duration_cast<chrono::microseconds>(end - start).count();

        const bool ok = equalOutputs(expected, actual);
        if (ok) ++passed;
        totalUs += elapsedUs;

        if (elapsedUs > slowestUs) {
            slowestUs = elapsedUs;
            slowestIndex = i;
        }
        if (elapsedUs > TIME_LIMIT_US) warned = true;

        cout << (i + 1) << " | " << tc.name << " | " << (ok ? "PASS" : "FAIL")
             << " | " << elapsedUs << " us"
             << " | input size " << (tc.ops.size() - 1) << '\n';

        if (!ok) {
            cout << "  input:    " << truncateString(testInputToString(tc)) << '\n';
            cout << "  expected: " << truncateString(outputsToString(expected)) << '\n';
            cout << "  actual:   " << truncateString(outputsToString(actual)) << '\n';
        }
    }

    cout << "\nSummary\n";
    cout << "passed: " << passed << "/100\n";
    cout << "total time: " << totalUs << " us\n";
    cout << fixed << setprecision(2);
    cout << "average time: " << (static_cast<double>(totalUs) / 100.0) << " us\n";
    cout << "slowest case: " << (slowestIndex + 1) << '/' << tests[slowestIndex].name
         << '/' << slowestUs << " us\n";
    if (warned) {
        cout << "WARNING: at least one case exceeded TIME_LIMIT_US=" << TIME_LIMIT_US << " us\n";
    }

    return passed == 100 ? 0 : 1;
}
