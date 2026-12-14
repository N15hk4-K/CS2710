// ===========================================================================
// DRIVER -- do not modify
// ===========================================================================
//
// Reads commands from standard input and prints one line of output per query.
// Q1: insert comes from btree_ref.so, search comes from your solution.cpp.
// Q2: insert comes from your solution.cpp, search comes from btree_ref.so.
//
// INPUT
//   first line:  the order of the tree
//   then one command per line, until the input ends:
//
//     insert <key>   insert a key (prints nothing)
//     search <key>   print whether the key is in the tree
//     keys           print every key in the tree in ascending order
//     size           print how many keys have been inserted
//     height         print how many levels the tree has
//     check          print "ok", or the first B-tree rule that is broken
//
// OUTPUT
//   one line per search, keys, size, height and check command.
// ===========================================================================

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "btree.hpp"

namespace {

void collect_keys(BTreeNode *node, std::vector<int> &out, int depth = 0) {
  if (!node || depth > 64)
    return;

  for (size_t i = 0; i < node->keys.size(); ++i) {
    if (i < node->children.size())
      collect_keys(node->children[i], out, depth + 1);
    out.push_back(node->keys[i]);
  }

  if (node->children.size() == node->keys.size() + 1)
    collect_keys(node->children.back(), out, depth + 1);
}

int height(BTreeNode *node, int depth = 0) {
  if (!node || depth > 64)
    return 0;

  int deepest = 0;
  for (BTreeNode *child : node->children)
    if (child)
      deepest = std::max(deepest, height(child, depth + 1));

  return deepest + 1;
}

std::string label(BTreeNode *node) {
  if (!node)
    return "[null]";

  std::string out = "[";
  for (size_t i = 0; i < node->keys.size(); ++i) {
    if (i > 0)
      out += " | ";
    out += std::to_string(node->keys[i]);
  }
  return out + "]";
}

void find_problems(BTreeNode *node, size_t order, bool is_root, int depth,
                   int &leaf_depth, std::vector<std::string> &out) {
  if (!node)
    return;

  if (depth > 64) {
    out.push_back(
        "tree is more than 64 levels deep (does a child point back up?)");
    return;
  }

  const std::string here = "node " + label(node);

  if (node->children.size() != node->keys.size() + 1)
    out.push_back(here + " has " + std::to_string(node->keys.size()) +
                  " keys but " + std::to_string(node->children.size()) +
                  " children (must be keys + 1)");

  if (node->children.size() > order)
    out.push_back(here + " has " + std::to_string(node->children.size()) +
                  " children, more than the order " + std::to_string(order));

  for (size_t i = 1; i < node->keys.size(); ++i) {
    if (node->keys[i - 1] >= node->keys[i]) {
      out.push_back(here + " does not have its keys in increasing order");
      break;
    }
  }

  const size_t least_keys = (order + 1) / 2 - 1;

  if (!is_root && node->keys.size() < least_keys)
    out.push_back(here + " holds " + std::to_string(node->keys.size()) +
                  " keys, fewer than the " + std::to_string(least_keys) +
                  " a node of order " + std::to_string(order) + " needs");

  bool is_leaf = true;
  for (BTreeNode *child : node->children) {
    if (child) {
      is_leaf = false;
      break;
    }
  }

  if (is_leaf) {
    if (leaf_depth < 0)
      leaf_depth = depth;
    else if (leaf_depth != depth)
      out.push_back("leaf " + label(node) + " is at depth " +
                    std::to_string(depth) + " but another leaf is at depth " +
                    std::to_string(leaf_depth) + " (the tree is unbalanced)");
    return;
  }

  if (is_root && node->keys.empty())
    out.push_back("the root has children but no keys");

  for (size_t i = 0; i < node->children.size(); ++i) {
    if (!node->children[i])
      out.push_back(here + " mixes real children with a null child at index " +
                    std::to_string(i));
    else
      find_problems(node->children[i], order, false, depth + 1, leaf_depth, out);
  }
}

std::string check(BTree &tree) {
  std::vector<std::string> problems;
  int leaf_depth = -1;

  find_problems(tree.head, tree.order, true, 0, leaf_depth, problems);

  std::vector<int> keys;
  collect_keys(tree.head, keys);

  for (size_t i = 1; i < keys.size(); ++i) {
    if (keys[i - 1] >= keys[i]) {
      problems.push_back("the keys are not sorted from left to right");
      break;
    }
  }

  return problems.empty() ? "ok" : problems.front();
}

} // namespace

int main() {
  size_t order = 0;

  if (!(std::cin >> order))
    return 0;

  try {
    BTree tree(order);
    std::string command;

    while (std::cin >> command) {
      if (command == "insert") {
        int key = 0;
        if (!(std::cin >> key))
          break;
        tree.insert(key);

      } else if (command == "search") {
        int key = 0;
        if (!(std::cin >> key))
          break;
        std::cout << "search " << key << " "
                  << (tree.contains(key) ? "FOUND" : "NOT FOUND") << '\n';

      } else if (command == "keys") {
        std::vector<int> keys;
        collect_keys(tree.head, keys);

        std::cout << "keys:";
        if (keys.empty())
          std::cout << " (none)";
        for (int key : keys)
          std::cout << ' ' << key;
        std::cout << '\n';

      } else if (command == "size") {
        std::cout << "size: " << tree.size << '\n';

      } else if (command == "height") {
        std::cout << "height: " << height(tree.head) << '\n';

      } else if (command == "check") {
        std::cout << "check: " << check(tree) << '\n';

      } else {
        std::cout << "unknown command: " << command << '\n';
      }
    }

  } catch (const std::invalid_argument &error) {
    std::cout << "error: " << error.what() << '\n';
  }

  return 0;
}
