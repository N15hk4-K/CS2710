#ifndef BTREE_HPP
#define BTREE_HPP

#include <stdexcept>
#include <vector>

// ===========================================================================
// B-TREE -- Q2: INSERTION
// ===========================================================================
//
// WHAT YOU HAVE TO IMPLEMENT (in solution.cpp)
// --------------------------------------------
//   BTreeNode::insert_key        place a key (and a new right child) into a node
//   BTreeNode::split             split an overfull node and report the promotion
//   BTreeNode::insert            recursive insert, returns split info
//   BTree::insert                entry point, handles empty tree and root splits
//
// Implement them in that order: each one is used by the ones below it.
//
// Search (contains) and get_child_index live in btree_ref.so (a binary you
// cannot read). Your insert code still calls get_child_index as usual; the
// provided library supplies it. main.cpp calls your insert and that search.
//
// WHAT YOU MUST NOT CHANGE
// ------------------------
// Write only inside the `// TODO: implement` bodies in solution.cpp.
// Everything in this header stays exactly as it is: the same members, the
// same signatures, and no extra container keeping the keys on the side.
// The keys live in the nodes. The tests refuse to build if the classes
// have been altered.
//
// BUILD
// -----
//   make
//   ./btree          (then type commands on stdin; Ctrl-D to finish)
//
// ===========================================================================

struct BTreeNode;
struct BTree;

// Value returned by the recursive insert so a node can tell its parent what
// happened underneath it.
//
//   split    == false  ->  the subtree absorbed the key, parent does nothing
//   split    == true   ->  the child split; `promoted` must be inserted into
//                          the parent, with `right` as the child immediately
//                          to the right of that key
struct InsertResult {
  bool split = false;
  int promoted = 0;
  BTreeNode *right = nullptr;
};

struct BTreeNode {
  // Creates an empty node (no keys, no children). Used for the right-hand node
  // produced by a split and for a freshly created root.
  BTreeNode(size_t max_children) {
    this->max_children = max_children;
  }

  // Creates a leaf holding a single key. Note the two null children: this is
  // what keeps children.size() == keys.size() + 1 for leaves.
  BTreeNode(int key, size_t max_children) {
    this->max_children = max_children;
    keys.push_back(key);
    children.push_back(nullptr);
    children.push_back(nullptr);
  }

  // Recursively frees the whole subtree. `delete nullptr` is legal, so the
  // null children of a leaf need no special handling.
  ~BTreeNode() {
    for (BTreeNode *child : children)
      delete child;
  }

  InsertResult insert(int key);
  bool contains(int key);

  std::vector<int> keys;             // sorted keys stored in this node
  std::vector<BTreeNode *> children; // always keys.size() + 1 entries
  size_t max_children;               // the order m of the tree

  size_t get_child_index(int key);
  void insert_key(int key, BTreeNode *right);
  InsertResult split();
};

struct BTree {
  // Order below 3 would make splitting impossible, so it is rejected.
  BTree(size_t order) {
    this->order = order;
    if (order < 3)
      throw std::invalid_argument("BTree order must be at least 3");
  }

  ~BTree() { delete head; }

  void insert(int key);
  bool contains(int key);

  BTreeNode *head = nullptr; // root of the tree, null while the tree is empty
  size_t order;              // maximum number of children per node
  size_t size = 0;           // number of keys inserted so far
};

#endif
