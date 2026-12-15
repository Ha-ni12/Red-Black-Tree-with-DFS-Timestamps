#include <iostream>
#include <fstream>
#include <string>
#include <stack>
#include <vector>
#include <cstring>

using namespace std;

enum Color
{
    RED,
    BLACK
};

struct RBTNode
{
    string name;
    Color color;
    RBTNode *left, *right, *parent;
    int discovery_time;
    int finish_time;

    RBTNode(string val) : name(val), color(RED), left(nullptr), right(nullptr),
                          parent(nullptr), discovery_time(0), finish_time(0) {}
};

class RBTree
{
private:
    RBTNode *root;
    int dfs_time;

    void leftRotate(RBTNode *x);
    void rightRotate(RBTNode *y);
    void fixInsert(RBTNode *z);
    void fixDelete(RBTNode *x);
    void transplant(RBTNode *u, RBTNode *v);
    RBTNode *minimum(RBTNode *node);
    void dfsVisit(RBTNode *node);
    void printTreeHelper(RBTNode *root, string indent, bool last);

public:
    RBTree() : root(nullptr), dfs_time(0) {}
    ~RBTree();

    void insert(string key);
    void remove(string key);
    RBTNode *search(string key);
    void dfsTraversal();
    RBTNode *query(int d, int f);
    void printTree();
    void clear();

private:
    void clearHelper(RBTNode *node);
};

void RBTree::leftRotate(RBTNode *x)
{
    RBTNode *y = x->right;
    x->right = y->left;
    if (y->left)
        y->left->parent = x;
    y->parent = x->parent;
    if (!x->parent)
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
    if (x->right)
        x->right->parent = y;
    x->parent = y->parent;
    if (!y->parent)
        root = x;
    else if (y == y->parent->right)
        y->parent->right = x;
    else
        y->parent->left = x;
    x->right = y;
    y->parent = x;
}

void RBTree::fixInsert(RBTNode *z)
{
    while (z != root && z->parent->color == RED)
    {
        if (z->parent == z->parent->parent->left)
        {
            RBTNode *y = z->parent->parent->right;
            if (y && y->color == RED)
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
            if (y && y->color == RED)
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

void RBTree::insert(string key)
{
    RBTNode *z = new RBTNode(key);
    RBTNode *y = nullptr;
    RBTNode *x = root;
    while (x)
    {
        y = x;
        x = (z->name < x->name) ? x->left : x->right;
    }
    z->parent = y;
    if (!y)
        root = z;
    else if (z->name < y->name)
        y->left = z;
    else
        y->right = z;
    fixInsert(z);
}

RBTNode *RBTree::minimum(RBTNode *node)
{
    while (node->left)
        node = node->left;
    return node;
}

void RBTree::transplant(RBTNode *u, RBTNode *v)
{
    if (!u->parent)
        root = v;
    else if (u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;
    if (v)
        v->parent = u->parent;
}

void RBTree::fixDelete(RBTNode *x)
{
    while (x != root && (!x || x->color == BLACK))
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
            if ((!w->left || w->left->color == BLACK) && (!w->right || w->right->color == BLACK))
            {
                w->color = RED;
                x = x->parent;
            }
            else
            {
                if (!w->right || w->right->color == BLACK)
                {
                    if (w->left)
                        w->left->color = BLACK;
                    w->color = RED;
                    rightRotate(w);
                    w = x->parent->right;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                if (w->right)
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
            if ((!w->left || w->left->color == BLACK) && (!w->right || w->right->color == BLACK))
            {
                w->color = RED;
                x = x->parent;
            }
            else
            {
                if (!w->left || w->left->color == BLACK)
                {
                    if (w->right)
                        w->right->color = BLACK;
                    w->color = RED;
                    leftRotate(w);
                    w = x->parent->left;
                }
                w->color = x->parent->color;
                x->parent->color = BLACK;
                if (w->left)
                    w->left->color = BLACK;
                rightRotate(x->parent);
                x = root;
            }
        }
    }
    if (x)
        x->color = BLACK;
}

void RBTree::remove(string key)
{
    RBTNode *z = search(key);
    if (!z)
    {
        cout << "Invalid Operation" << endl;
        return;
    }
    RBTNode *y = z, *x;
    Color y_original_color = y->color;
    if (!z->left)
    {
        x = z->right;
        transplant(z, z->right);
    }
    else if (!z->right)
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
            if (x)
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

RBTNode *RBTree::search(string key)
{
    RBTNode *current = root;
    while (current)
    {
        if (key == current->name)
            return current;
        current = (key < current->name) ? current->left : current->right;
    }
    return nullptr;
}

void RBTree::dfsVisit(RBTNode *node)
{
    if (!node)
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
    stack<RBTNode *> s;
    RBTNode *current = root;
    while (current || !s.empty())
    {
        while (current)
        {
            s.push(current);
            current = current->left;
        }
        current = s.top();
        s.pop();
        cout << current->name << " (" << (current->color == RED ? "RED" : "BLACK")
             << ") : d=" << current->discovery_time << ", f=" << current->finish_time << endl;
        current = current->right;
    }
}

RBTNode *RBTree::query(int d, int f)
{
    stack<RBTNode *> s;
    RBTNode *current = root;
    while (current || !s.empty())
    {
        while (current)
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

void RBTree::printTreeHelper(RBTNode *node, string indent, bool last)
{
    if (node)
    {
        cout << indent;
        cout << (last ? ". " : "| ");
        indent += (last ? "   " : "|  ");
        cout << node->name << "(" << (node->color == RED ? "RED" : "BLACK") << ")" << endl;
        printTreeHelper(node->left, indent, false);
        printTreeHelper(node->right, indent, true);
    }
}

void RBTree::printTree()
{
    printTreeHelper(root, "", true);
}

void RBTree::clearHelper(RBTNode *node)
{
    if (node)
    {
        clearHelper(node->left);
        clearHelper(node->right);
        delete node;
    }
}

void RBTree::clear()
{
    clearHelper(root);
    root = nullptr;
}

RBTree::~RBTree()
{
    clear();
}

int main()
{
    RBTree tree;
    ifstream infile("input.txt");
    if (!infile.is_open())
    {
        cerr << "Error: Could not open the file!" << endl;
        return 1;
    }
    string command;
    while (getline(infile, command))
    {
        command.erase(0, command.find_first_not_of(" \t"));
        command.erase(command.find_last_not_of(" \t") + 1);
        if (command.empty())
            continue;
        if (command.substr(0, 6) == "insert")
        {
            string key = command.substr(7);
            tree.insert(key);
            cout << "Inserted: " << key << endl;
        }
        else if (command.substr(0, 6) == "remove")
        {
            string key = command.substr(7);
            tree.remove(key);
            cout << "Removed: " << key << endl;
        }
        else if (command == "dfs")
        {
            tree.dfsTraversal();
        }
        else
        {
            cout << "Unknown command: " << command << endl;
        }
    }
    cout << "Press Enter to exit..." << endl;
    cin.get();
    infile.close();
    return 0;
}
