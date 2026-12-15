// Automated Red-Black Tree invariant test harness.
//
// Inserts and removes keys and verifies all Red-Black Tree invariants
// after every single operation:
//   0. Root is black.
//   1. The tree remains a valid binary search tree.
//   2. No red node has a red child.
//   3. Every path from a node to its NIL leaves has the same black height.
//
// Returns 0 (pass) or 1 (fail) for use in CI.

#include "../rbtree.h"

#include <iostream>
#include <string>
#include <vector>

static int failures = 0;

static void check(bool cond, const std::string &msg)
{
    if (!cond)
    {
        std::cout << "FAIL: " << msg << std::endl;
        ++failures;
    }
}

// Reorder keys (e.g. shuffled) so tests exercise balancing, not sorted inputs.
int main()
{
    RBTree tree;

    std::vector<int> keys = {
        50, 30, 70, 20, 40, 60, 80, 10, 15, 45, 55, 65, 90, 5, 25, 35, 62, 68, 95, 85,
        12, 18, 22, 28, 33, 37, 42, 47, 52, 58, 63, 66, 72, 78, 88, 92, 98, 3, 7, 11
    };

    // --- Insert all, checking invariants after each insert ---
    for (size_t i = 0; i < keys.size(); ++i)
    {
        tree.insert(std::to_string(keys[i]));
        check(tree.verifyInvariants(), "invariants after insert key " + std::to_string(keys[i]));
    }

    // --- All keys must be findable ---
    for (int k : keys)
        check(tree.search(std::to_string(k)) != nullptr, "search finds " + std::to_string(k));

    // --- Remove all, checking invariants after each remove ---
    for (int k : keys)
    {
        tree.remove(std::to_string(k));
        check(tree.verifyInvariants(), "invariants after remove key " + std::to_string(k));
    }

    // --- Tree must be empty again ---
    check(tree.empty(), "tree is empty after removing all keys");

    // --- Insert / remove interleaved (stress balancing + deletion cases) ---
    RBTree t2;
    std::vector<std::pair<std::string, bool>> ops;
    for (int i = 1; i <= 200; ++i)
    {
        ops.push_back({"insert", true});
        ops.push_back({"insert", true});
        if (i % 2 == 0)
            ops.push_back({"remove", true});
    }
    for (size_t i = 0; i < ops.size(); ++i)
    {
        const std::string key = std::to_string(i % 137);
        if (ops[i].first == "insert")
            t2.insert(key);
        else
            t2.remove(key);
        check(t2.verifyInvariants(), "interleaved op " + std::to_string(i) + " (" + ops[i].first + " " + key + ")");
    }

    // --- Duplicate insert is a no-op and keeps tree valid ---
    RBTree t3;
    t3.insert("a");
    t3.insert("a"); // duplicate
    check(t3.verifyInvariants(), "duplicate insert keeps tree valid");
    check(t3.search("a") != nullptr, "duplicate search still works");

    // --- Removing a missing key is safe ---
    t3.remove("zzz");
    check(t3.verifyInvariants(), "removing missing key keeps tree valid");

    if (failures == 0)
    {
        std::cout << "ALL RB-TREE TESTS PASSED (" << 2 * keys.size() + /* searches */ keys.size()
                  << " ops, invariants held after every mutation)" << std::endl;
        return 0;
    }

    std::cout << failures << " assertion(s) failed" << std::endl;
    return 1;
}