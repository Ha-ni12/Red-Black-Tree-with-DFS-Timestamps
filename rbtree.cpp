#include "rbtree.h"

#include <iostream>
#include <stack>

// ---------------------------------------------------------------------------
// Construction / destruction
// ---------------------------------------------------------------------------

RBTree::RBTree() : dfs_time(0)
{
    nil = new RBTNode("__NIL__", BLACK);
    nil->left = nil->right = nil;
    nil->parent = nil;
    root = nil;
}

void RBTree::clearHelper(RBTNode *node)
{
    if (node != nullptr && node != nil)
    {
        clearHelper(node->left);
        clearHelper(node->right);
        delete node;
    }
}

void RBTree::clear()
{
    clearHelper(root);
    root = nil;
}

RBTree::~RBTree()
{
    clearHelper(root);
    delete nil;   // free the shared sentinel
}

// ---------------------------------------------------------------------------
// Rotations (use sentinel `nil` as the leaf)
// ---------------------------------------------------------------------------

void RBTree::leftRotate(RBTNode *x)
{
    RBTNode *y = x->right;
    x->right = y->left;
    if (y->left != nil)
        y->left->parent = x;
    y->parent = x->parent;
    if (x->parent == nil)
        root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;
    y->left = x;
    x->parent = y;
}

void RBTree::rightRotate(RBTNode *y)
{
    RBTNode *x = y->left;
    y->left = x->right;
    if (x->right != nil)
        x->right->parent = y;
    x->parent = y->parent;
    if (y->parent == nil)
        root = x;
    else if (y == y->parent->right)
        y->parent->right = x;
    else
        y->parent->left = x;
    x->right = y;
    y->parent = x;
}

// ---------------------------------------------------------------------------
// Insert
// ---------------------------------------------------------------------------

void RBTree::fixInsert(RBTNode *z)
{
    while (z->parent->color == RED)
    {
        if (z->parent == z->parent->parent->left)
        {
            RBTNode *y = z->parent->parent->right;
            if (y->color == RED)
            {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->right)
                {
                    z = z->parent;
                    leftRotate(z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rightRotate(z->parent->parent);
            }
        }
        else
        {
            RBTNode *y = z->parent->parent->left;
            if (y->color == RED)
            {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->left)
                {
                    z = z->parent;
                    rightRotate(z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                leftRotate(z->parent->parent);
            }
        }
    }
    root->color = BLACK;
}

void RBTree::insert(std::string key)
{
    if (search(key))
        return; // no duplicates

    RBTNode *z = new RBTNode(key, RED);
    RBTNode *y = nil;
    RBTNode *x = root;

    while (x != nil)
    {
        y = x;
        x = (z->name < x->name) ? x->left : x->right;
    }

    z->parent = y;
    z->left = z->right = nil;
    if (y == nil)
        root = z;
    else if (z->name < y->name)
        y->left = z;
    else
        y->right = z;

    fixInsert(z);
}

// ---------------------------------------------------------------------------
// Delete
// ---------------------------------------------------------------------------

RBTNode *RBTree::minimum(RBTNode *node)
{
    while (node->left != nil)
        node = node->left;
    return node;
}

void RBTree::transplant(RBTNode *u, RBTNode *v)
{
    if (u->parent == nil)
        root = v;
    else if (u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;
    v->parent = u->parent;
}

void RBTree::fixDelete(RBTNode *x)
{
    while (x != root && x->color == BLACK)
    {
        if (x == x->parent->left)
        {
            RBTNode *w = x->parent->right;
            if (w->color == RED)
            {
                w->color = BLACK;
                x->parent->color = RED;
                leftRotate(x->parent);
                w = x->parent->right;
            }
            if (w->left->color == BLACK && w->right->color == BLACK)
            {
                w->color = RED;
                x = x->parent;
            }
            else
            {
                if (w->right->color == BLACK)
                {
                    w->left->color = BLACK;
                    w->color = RED;
                    rightRotate(w);
                    w = x->parent->right;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->right->color = BLACK;
                leftRotate(x->parent);
                x = root;
            }
        }
        else
        {
            RBTNode *w = x->parent->left;
            if (w->color == RED)
            {
                w->color = BLACK;
                x->parent->color = RED;
                rightRotate(x->parent);
                w = x->parent->left;
            }
            if (w->right->color == BLACK && w->left->color == BLACK)
            {
                w->color = RED;
                x = x->parent;
            }
            else
            {
                if (w->left->color == BLACK)
                {
                    w->right->color = BLACK;
                    w->color = RED;
                    leftRotate(w);
                    w = x->parent->left;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->left->color = BLACK;
                rightRotate(x->parent);
                x = root;
            }
        }
    }
    x->color = BLACK;
}

void RBTree::remove(std::string key)
{
    RBTNode *z = search(key);
    if (z == nullptr)
    {
        std::cout << "Invalid Operation" << std::endl;
        return;
    }

    RBTNode *y = z;
    RBTNode *x;
    Color y_original_color = y->color;

    if (z->left == nil)
    {
        x = z->right;
        transplant(z, z->right);
    }
    else if (z->right == nil)
    {
        x = z->left;
        transplant(z, z->left);
    }
    else
    {
        y = minimum(z->right);
        y_original_color = y->color;
        x = y->right;
        if (y->parent == z)
        {
            x->parent = y;
        }
        else
        {
            transplant(y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        transplant(z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    if (y_original_color == BLACK)
        fixDelete(x);

    delete z;
}

// ---------------------------------------------------------------------------
// Search & traversal
// ---------------------------------------------------------------------------

RBTNode *RBTree::search(std::string key)
{
    RBTNode *current = root;
    while (current != nil)
    {
        if (key == current->name)
            return current;
        current = (key < current->name) ? current->left : current->right;
    }
    return nullptr;
}

void RBTree::dfsVisit(RBTNode *node)
{
    if (node == nil)
        return;
    node->discovery_time = dfs_time++;
    dfsVisit(node->left);
    dfsVisit(node->right);
    node->finish_time = dfs_time++;
}

void RBTree::dfsTraversal()
{
    dfs_time = 1;
    dfsVisit(root);
    std::stack<RBTNode *> s;
    RBTNode *current = root;
    while (current != nil || !s.empty())
    {
        while (current != nil)
        {
            s.push(current);
            current = current->left;
        }
        current = s.top();
        s.pop();
        if (current != nil)
        {
            std::cout << current->name << " (" << (current->color == RED ? "RED" : "BLACK")
                      << ") : d=" << current->discovery_time << ", f=" << current->finish_time << std::endl;
            current = current->right;
        }
    }
}

RBTNode *RBTree::query(int d, int f)
{
    std::stack<RBTNode *> s;
    RBTNode *current = root;
    while (current != nil || !s.empty())
    {
        while (current != nil)
        {
            s.push(current);
            current = current->left;
        }
        current = s.top();
        s.pop();
        if (current->discovery_time == d && current->finish_time == f)
            return current;
        current = current->right;
    }
    return nullptr;
}

void RBTree::printTreeHelper(RBTNode *node, std::string indent, bool last)
{
    if (node != nil)
    {
        std::cout << indent;
        std::cout << (last ? ". " : "| ");
        indent += (last ? "   " : "|  ");
        std::cout << node->name << "(" << (node->color == RED ? "RED" : "BLACK") << ")" << std::endl;
        printTreeHelper(node->left, indent, false);
        printTreeHelper(node->right, indent, true);
    }
}

void RBTree::printTree()
{
    printTreeHelper(root, "", true);
}

// ---------------------------------------------------------------------------
// Invariant verification (used by the automated test harness and `verify`)
// ---------------------------------------------------------------------------

int RBTree::blackHeight(RBTNode *node, bool &ok)
{
    if (node == nil)
        return 1; // NIL is black

    if (node->color == RED)
    {
        if (node->left->color == RED || node->right->color == RED)
            ok = false;
    }

    int leftBH = blackHeight(node->left, ok);
    int rightBH = blackHeight(node->right, ok);

    if (leftBH != rightBH)
        ok = false;

    return leftBH + (node->color == BLACK ? 1 : 0);
}

bool RBTree::isBst(RBTNode *node, std::string &minKey, std::string &maxKey)
{
    if (node == nil)
        return true;

    std::string lmin, lmax, rmin, rmax;
    if (!isBst(node->left, lmin, lmax))
        return false;
    if (!isBst(node->right, rmin, rmax))
        return false;

    if (node->left != nil && !(lmax < node->name))
        return false;
    if (node->right != nil && !(node->name < rmin))
        return false;

    minKey = (node->left != nil) ? lmin : node->name;
    maxKey = (node->right != nil) ? rmax : node->name;
    return true;
}

bool RBTree::verifyInvariants()
{
    if (root == nil)
        return true;

    bool ok = true;

    // 0. Root must be black.
    if (root->color != BLACK)
        ok = false;

    // 1. BST ordering.
    std::string mn, mx;
    if (!isBst(root, mn, mx))
        ok = false;

    // 2. No red-to-red edge; uniform black height.
    blackHeight(root, ok);

    return ok;
}