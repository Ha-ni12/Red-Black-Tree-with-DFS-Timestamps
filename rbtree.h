#ifndef RBTREE_H
#define RBTREE_H

#include <string>

enum Color
{
    RED,
    BLACK
};

// Red-Black node. `nil` NIL sentinel is a single shared BLACK node.
struct RBTNode
{
    std::string name;
    Color color;
    RBTNode *left, *right, *parent;
    int discovery_time;
    int finish_time;

    RBTNode(std::string val, Color c = RED)
        : name(val), color(c), left(nullptr), right(nullptr),
          parent(nullptr), discovery_time(0), finish_time(0) {}
};

class RBTree
{
private:
    RBTNode *root;
    RBTNode *nil;   // shared NIL sentinel (always BLACK)
    int dfs_time;

    void leftRotate(RBTNode *x);
    void rightRotate(RBTNode *y);
    void fixInsert(RBTNode *z);
    void fixDelete(RBTNode *x);
    void transplant(RBTNode *u, RBTNode *v);
    RBTNode *minimum(RBTNode *node);
    void dfsVisit(RBTNode *node);
    void printTreeHelper(RBTNode *node, std::string indent, bool last);

    // Invariant-checking helpers (exposed via verifyInvariants)
    int blackHeight(RBTNode *node, bool &ok);
    bool isBst(RBTNode *node, std::string &minKey, std::string &maxKey);

    void clearHelper(RBTNode *node);

public:
    RBTree();
    ~RBTree();

    void insert(std::string key);
    void remove(std::string key);
    RBTNode *search(std::string key);
    void dfsTraversal();
    RBTNode *query(int d, int f);
    void printTree();
    void clear();
    bool empty() const { return root == nil; }

    // Verifies all Red-Black Tree invariants. Returns true if valid.
    bool verifyInvariants();
};

#endif // RBTREE_H