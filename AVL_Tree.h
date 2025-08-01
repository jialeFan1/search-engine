#ifndef AVL_TREE_H
#define AVL_TREE_H

#define DEBUG

#include <stdexcept>
#include <algorithm>
#include <iostream>
#include <queue> // for level-order traversal
#include <map>

using namespace std;

template <typename Keytype, typename valueType>
class AvlTree
{
private:
    struct AvlNode
    {
        Keytype key;
        valueType value;
        size_t height;
        AvlNode *left, *right;

        AvlNode(const Keytype &key, const valueType &value)
            : key(key), value(value), height(1), left(nullptr), right(nullptr) {}
    };

    AvlNode *root;

public:
    /**
     * @brief Default constructor
     */
    AvlTree() : root{nullptr}
    {
    }

    /**
     * @brief Rule-of-3 Part 2: Destroy the Binary Search Tree object using the internal
     *   function makeEmpty().
     */
    ~AvlTree()
    {
        makeEmpty();
    }

     /**
     * @brief Rule-of-3 Part 1: Copy constructor uses internal function clone().
     */
    AvlTree &operator=(const AvlTree &rhs)
    {
        makeEmpty();
        root = clone(rhs.root);
        return *this;
    }

    /**
     * Returns true if x is found in the tree.
     */
    bool contains(const Keytype &x) const
    {
        return contains(x, root);
    }

    /**
     * Test if the tree is logically empty.
     * Return true if empty, false otherwise.
     */
    bool isEmpty() const
    {
        return root == nullptr;
    }

    /**
     * Print the tree contents in sorted order.
     */
    void printTreeSort(ostream &out = cout) const
    {
        printTreeSort(root, out);
    }

    void printTreeByLevel(ostream &out = cout) const
    {
        printTreeByLevel(root, out);
    }

    /**
     * Print the tree structure.
     */
    void prettyPrintTree() const
    {
        prettyPrintTree("", root, false);
    }

    /**
     * Make the tree empty.
     */
    void makeEmpty()
    {
        makeEmpty(root);
    }

    /**
     * Remove x from the tree. Nothing is done if x is not found.
     */
    void remove(const Keytype &x)
    {
        remove(x, root);
    }

    // use for insert person and org to tree.
    void insertWithVector(const Keytype &key, const valueType &vector)
    {
        insertTonode(key, vector);
    }

    valueType searchIntree(const Keytype &SearchKey)
    {
        return searchIntree(SearchKey, root);
    }

    void insert(const Keytype &key, const valueType &tree, AvlNode *&root)
    {
        NormalInsert(key, tree, root);
    }

    void insertTextTree(const Keytype &key, const string &file_path, const int &cnt)
    {
        insertToTT(key, file_path, cnt, root);
    }
    AvlNode *getRoot() const
    {
        return root;
    }

    // inOrderTraversal used to store tree to file.
    template <typename Func>
    void inOrderTraversal(Func func) const
    {
        inOrderTraversal(root, func);
    }

private:
    template <typename Func>
    void inOrderTraversal(AvlNode *node, Func func) const
    {
        if (node == nullptr)
        {
            return;
        }
        inOrderTraversal(node->left, func);
        func(node->key, node->value);
        inOrderTraversal(node->right, func);
    }
    void insertToTT(const Keytype &key, const string &file_path, const int &cnt, AvlNode *&current)
    {
        if (current == nullptr)
        {
            map<string, int> frq;
            frq[file_path] = cnt;
            current = new AvlNode(key, frq);
            return;
        }

        if (key < current->key)
        {
            insertToTT(key, file_path, cnt, current->left);
        }
        else if (key > current->key)
        {
            insertToTT(key, file_path, cnt, current->right);
        }
        else
        {
            auto it = current->value.find(file_path);
            if (it != current->value.end())
            {
                // If the file path is found, update the count
                it->second++;
            }
            else
            {
                // If the file path is not found, add it to the map
                current->value[file_path] = cnt;
            }
        }
        balance(current);
    }

    void NormalInsert(const Keytype &key, const valueType &tree, AvlNode *&root)
    {
        if (root == nullptr)
        {
            root = new AvlNode(key, tree);
            return;
        }

        if (key < root->key)
        {
            NomalInsertinsert(key, tree, root->left);
        }
        else
        {
            NomalInsertinsert(key, tree, root->right);
        }
        balance(root);
    }

    valueType searchIntree(const Keytype &SearchKey, AvlNode *t) const
    {
        if (t == nullptr)
        {
            return valueType();
            ; // Empty vector if the key is not found.
        }

        if (SearchKey < t->key)
        {
            return searchIntree(SearchKey, t->left); // Search in the left subtree
        }
        else if (t->key < SearchKey)
        {
            return searchIntree(SearchKey, t->right); // Search in the right subtree
        }
        else
        {
            return t->value; // Key found, return the associated value (vector)
        }
    }

    void insertTonode(const Keytype &key, const valueType &vector)
    {
        if (root == nullptr)
        {
            root = new AvlNode(key, vector);
            return;
        }

        AvlNode *current = root;
        while (true)
        {
            if (key == current->key)
            {
                // Key already exists, update the value
                current->value.push_back(vector.at(0));
                return;
            }
            else if (key < current->key)
            {
                if (current->left == nullptr)
                {
                    current->left = new AvlNode(key, vector);
                    break;
                }
                else
                {
                    current = current->left;
                }
            }
            else // key > current->key
            {
                if (current->right == nullptr)
                {
                    current->right = new AvlNode(key, vector);
                    break;
                }
                else
                {
                    current = current->right;
                }
            }
        }

        balance(root);
    }

    /**
     * Internal method to remove from a subtree.
     * x is the item to remove.
     * t is the node that roots the subtree.
     * Set the new root of the subtree.
     */
    void remove(const Keytype &x, AvlNode *&t)
    {
        if (t == nullptr)
        {
            return; // Item not found; do nothing
        }

        if (x < t->key)
        {
            remove(x, t->left); // Item is in the left subtree
        }
        else if (t->key < x)
        {
            remove(x, t->right); // Item is in the right subtree
        }
        else if (t->left != nullptr && t->right != nullptr) // Two children
        {
            // Replace the current node with the smallest node in the right subtree
            t->key = findMin(t->right)->key;
            t->value = findMin(t->right)->value;
            remove(t->key, t->right);
        }
        else
        {
            // Node with one or no child
            AvlNode *oldNode = t;
            t = (t->left != nullptr) ? t->left : t->right;
            delete oldNode;
        }

        // Balance the tree
        balance(t);
    }

    /**
     * Internal method to find the smallest item in a subtree t.
     * Return node containing the smallest item.
     */
    AvlNode *findMin(AvlNode *t) const
    {
        if (t == nullptr)
            return nullptr;

        if (t->left == nullptr)
            return t;

        return findMin(t->left);
    }

    /**
     * Internal method to test if an item is in a subtree.
     * x is item to search for.
     * t is the node that roots the tree.
     */
    bool contains(const Keytype &x, AvlNode *t) const
    {
        if (t == nullptr)
            return false;

        else if (x < t->key)
            return contains(x, t->left);
        else if (t->key < x)
            return contains(x, t->right);
        else
            return true; // Match
    }
    /****** NONRECURSIVE VERSION*************************
        bool contains( const Keytype & x, AvlNode *t ) const
        {
            while( t != nullptr )
                if( x < t->key )
                    t = t->left;
                else if( t->key < x )
                    t = t->right;
                else
                    return true;    // Match
            return false;   // No match
        }
    *****************************************************/

    /**
     * Internal method to make subtree empty.
     */
    void makeEmpty(AvlNode *&t)
    {
        if (t == nullptr)
            return;

        makeEmpty(t->left);
        makeEmpty(t->right);
        delete t;
        t = nullptr;
    }

    int height(AvlNode *t) const
    {
        return t == nullptr ? -1 : t->height;
    }
    
    void printTreeSort(AvlNode *t, ostream &out) const
    {
        if (t == nullptr)
            return;

        // recursion
        printTreeSort(t->left, out);
        out << t->key << " ";
        printTreeSort(t->right, out);
    }

    /**
     * Internal method to print a subtree rooted.
     * This is level-order traversal.
     * We use a loop and a queue an auxiliary data structure to remember what node to process next.
     */
    void printTreeByLevel(AvlNode *t, ostream &out) const
    {
        if (t == nullptr)
            return;

        AvlNode *current;
        queue<AvlNode *> q;

        // start with the root node in the queue
        q.push(t);

        while (!q.empty())
        {
            // take the next node from the front of the queue
            current = q.front();
            q.pop();
            out << current->key << " ";

            // add children to the end of the queue
            if (current->left != nullptr)
                q.push(current->left);

            if (current->right != nullptr)
                q.push(current->right);
        }
    }

    /**
     * Pretty print the tree structure
     * Uses preorder traversal with R and L swapped (NRL)
     *
     * Modified from: https://stackoverflow.com/questions/36802354/print-binary-tree-in-a-pretty-way-using-c
     */
    void prettyPrintTree(const std::string &prefix, const AvlNode *node, bool isRight) const
    {
        if (node == nullptr)
            return;

        std::cout << prefix;
        // Note: this uses unicode characters for the tree structure. They might not print correctly on
        // all systems (Windows!?!) and all types of output devices.
        std::cout << (isRight ? "├──" : "└──");
        // print the value of the node
        std::cout << node->key << std::endl;

        // enter the next tree level - left and right branch
        prettyPrintTree(prefix + (isRight ? "│   " : "    "), node->right, true);
        prettyPrintTree(prefix + (isRight ? "│   " : "    "), node->left, false);
    }

    // Avl manipulations

    /**
     * Return the height of node t or -1 if nullptr.
     */

    static const int ALLOWED_IMBALANCE = 1; // 1 is the default; more will make balancing cheaper
                                            // but the search less efficient.

    // Assume t is balanced or within one of being balanced since we check this after each manipulation
    // t represents alpha in the textbook
    void balance(AvlNode *&t)
    {
        if (t == nullptr)
            return;

        if (height(t->left) - height(t->right) > ALLOWED_IMBALANCE) // unbalancing insertion was left
        {
            if (height(t->left->left) >= height(t->left->right))
                rotateWithLeftChild(t); // case 1 (outside)
            else
                doubleWithLeftChild(t); // case 2 (inside)
        }
        else if (height(t->right) - height(t->left) > ALLOWED_IMBALANCE) // unbalancing insertion was right
        {
            if (height(t->right->right) >= height(t->right->left))
                rotateWithRightChild(t); // case 4 (outside)
            else
                doubleWithRightChild(t); // case 3 (inside)
        }

        // update height
        t->height = max(height(t->left), height(t->right)) + 1;
    }

    int max(int lhs, int rhs) const
    {
        return lhs > rhs ? lhs : rhs;
    }

    /**
     * Rotate binary tree node with left child.
     * For AVL trees, this is a single rotation for case 1.
     * Update heights, then set new root.
     */
    void rotateWithLeftChild(AvlNode *&k2)
    {
#ifdef DEBUG
        // cout << "need to rotateWithLeftChild for node " << k2->key << endl;
        // cout << "Before:" << endl;
        // prettyPrintTree();
#endif

        AvlNode *k1 = k2->left;
        k2->left = k1->right;
        k1->right = k2;
        k2->height = max(height(k2->left), height(k2->right)) + 1;
        k1->height = max(height(k1->left), k2->height) + 1;
        k2 = k1;
#ifdef DEBUG
        // cout << "After:" << endl;
        // prettyPrintTree();
#endif
    }

    /**
     * Rotate binary tree node with right child.
     * For AVL trees, this is a single rotation for case 4.
     * Update heights, then set new root.
     */
    void rotateWithRightChild(AvlNode *&k1)
    {
#ifdef DEBUG
        // cout << "need to rotateWithRightChild for node " << k1->key << endl;
        // cout << "Before:" << endl;
        // prettyPrintTree();

#endif

        AvlNode *k2 = k1->right;
        k1->right = k2->left;
        k2->left = k1;
        k1->height = max(height(k1->left), height(k1->right)) + 1;
        k2->height = max(height(k2->right), k1->height) + 1;
        k1 = k2;
#ifdef DEBUG
        // cout << "After:" << endl;
        // prettyPrintTree();
#endif
    }

    /**
     * Double rotate binary tree node: first left child.
     * with its right child; then node k3 with new left child.
     * For AVL trees, this is a double rotation for case 2.
     * Update heights, then set new root.
     */
    void doubleWithLeftChild(AvlNode *&k3)
    {
#ifdef DEBUG
        // cout << "doubleWithLeftChild" << endl;
#endif
        rotateWithRightChild(k3->left);
        rotateWithLeftChild(k3);
    }

    /**
     * Double rotate binary tree node: first right child.
     * with its left child; then node k1 with new right child.
     * For AVL trees, this is a double rotation for case 3.
     * Update heights, then set new root.
     */
    void doubleWithRightChild(AvlNode *&k1)
    {
#ifdef DEBUG
        // cout << "doubleWithRightChild" << endl;
#endif
        rotateWithLeftChild(k1->right);
        rotateWithRightChild(k1);
    }
};

#endif