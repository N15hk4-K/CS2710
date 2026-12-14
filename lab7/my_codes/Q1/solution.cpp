#include <algorithm>

#include "btree.hpp"

// ---------------------------------------------------------------------------
// BTreeNode::get_child_index
//
// Find where `key` fits in this node's sorted `keys`: the index of the first
// key that is >= `key`.
//
// Use this for all three of:
//   * where to insert `key` in `keys`
//   * which child to go to next
//   * which slot to check when asking if `key` is already here
// ---------------------------------------------------------------------------
size_t BTreeNode::get_child_index(int key) {
  // TODO: implement
  size_t index;
  for(index=0; index<keys.size(); index++){
    if(keys[index]>=key){
      return index;
    }
  }
  return index;
}

// ---------------------------------------------------------------------------
// BTreeNode::contains
//
// Return true if `key` is in this subtree.
//
// Steps:
//   1. index = get_child_index(key).
//   2. If index < keys.size() and keys[index] == key, return true.
//      (Check the bound first — index can be keys.size().)
//   3. If children[index] is null, this is a leaf: return false.
//   4. Else search in children[index].
// ---------------------------------------------------------------------------
bool BTreeNode::contains(int key) {
  // TODO: implement
  size_t index=get_child_index(key);
  if(index<keys.size() && keys[index]==key) return true;
  if(children[index]==nullptr) return false;
  return children[index]->contains(key);
}

// ---------------------------------------------------------------------------
// BTree::contains
//
// Search from the root. Return false if the tree is empty.
// ---------------------------------------------------------------------------
bool BTree::contains(int key) {
  // TODO: implement
  if(head==nullptr) return false;
  return head->contains(key);
}
