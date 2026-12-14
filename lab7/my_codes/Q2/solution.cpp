#include "btree.hpp"

// ---------------------------------------------------------------------------
// BTreeNode::insert_key
//
// Put `key` into this node in sorted order, and put `right` as the child just
// after that key.
//
// Steps:
//   1. index = get_child_index(key).
//   2. Insert `key` at that index in `keys`.
//   3. Insert `right` at index + 1 in `children` (not at index).
//
// The old child at `index` stays on the left of `key`; `right` goes on the
// right. `right` is null for a leaf insert, and a real node when taking a
// promoted key from a child that split. Same code for both.
//
// The node may become overfull — that is split()'s job, not this one's.
// ---------------------------------------------------------------------------
void BTreeNode::insert_key(int key, BTreeNode *right) {
  // TODO: implement
  size_t index = get_child_index(key);
  keys.insert(keys.begin()+index,key);
  children.insert(children.begin()+index+1, right);
}

// ---------------------------------------------------------------------------
// BTreeNode::split
//
// If this node is still within capacity, do nothing. If it overflowed, split
// it in half and promote the middle key.
//
// Steps:
//   1. If children.size() <= max_children, return {} (no split).
//   2. middle = keys.size() / 2; promoted = keys[middle].
//   3. Make a new empty node for the right half.
//   4. Move keys after middle, and children after middle, into that node.
//   5. Erase them from this node: keys from `middle` onward (so promoted
//      leaves too), children from `middle + 1` onward (child at middle stays).
//   6. Return {true, promoted, right_node}.
//
// Both halves must keep children.size() == keys.size() + 1. The promoted key
// is in neither half.
// ---------------------------------------------------------------------------
InsertResult BTreeNode::split() {
  // TODO: implement
  if(children.size()<=max_children) return {};
  size_t middle = keys.size()/2;
  int promoted=keys[middle];
  BTreeNode* right_node= new BTreeNode(max_children);
  right_node->keys.assign(keys.begin()+middle+1, keys.end());
  right_node->children.assign(children.begin()+middle+1, children.end());
  keys.erase(keys.begin()+middle, keys.end());
  children.erase(children.begin()+middle+1, children.end());
  return {true, promoted, right_node};
}

// ---------------------------------------------------------------------------
// BTreeNode::insert
//
// Insert `key` into this subtree. Return whether this node itself split.
//
// Steps:
//   1. index = get_child_index(key).
//   2. If children[index] is null (leaf): insert_key(key, nullptr).
//   3. Else recurse into that child. If it split, absorb with
//      insert_key(result.promoted, result.right).
//   4. Always finish with return split() so overflow can move up.
// ---------------------------------------------------------------------------
InsertResult BTreeNode::insert(int key) {
  // TODO: implement
  size_t index=get_child_index(key);
  if(children[index]==nullptr) insert_key(key, nullptr);
  else{
    InsertResult result=children[index]->insert(key);
    if(result.split==true) insert_key(result.promoted, result.right);
  }
  return split();
}

// ---------------------------------------------------------------------------
// BTree::insert
//
// Top-level insert. Handles an empty tree and a root that splits.
//
// Steps:
//   1. If head is null, make a one-key root, bump size, return.
//   2. Call head->insert(key).
//   3. If the root split, make a new root with the promoted key and children
//      (old head, result.right). Point head at it.
//   4. Increment size.
//
// Step 3 is the only place the tree gets taller.
// ---------------------------------------------------------------------------
void BTree::insert(int key) {
  // TODO: implement
  if(head==nullptr){
    head = new BTreeNode(key, order);
    size++;
    return;
  }
  InsertResult result=head->insert(key);
  if(result.split==true){
    BTreeNode* new_root=new BTreeNode(order);
    (new_root->children).push_back(head);
    //(new_root->children).push_back(result.right);
    //(new_root->keys).push_back(result.promoted);
    new_root->insert_key(result.promoted,result.right);
    head=new_root;
  }
  size++;
  return;
}
