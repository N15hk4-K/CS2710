#include <iostream>
#include <string>

struct Node {
  int key;
  int priority;
  Node *left;
  Node *right;
  int val;

  Node(int k, int p)
      : key(k), priority(p), left(nullptr), right(nullptr), val(p) {}
};

class Treap {
private:
  Node *root;
  int node_count;

  /* Write helpers */

  std::string recursivePrint(Node *node) {
    if (!node)
      return "";
    return std::to_string(node->key) + ":" + std::to_string(node->priority) +
           "(" + recursivePrint(node->left) + "," +
           recursivePrint(node->right) + ")";
  }

  void destroy(Node *node) {
    if (!node)
      return;
    destroy(node->left);
    destroy(node->right);
    delete node;
  }

  Node * rot_right(Node *root) {
    if(root->left == nullptr) {
      return nullptr;
    }
    Node * new_root = root->left;
    root->left = new_root->right;
    new_root->right = root;
    //now update val
    root->val = root->priority;
    if(root->left != nullptr) root->val += root->left->val;
    if(root->right != nullptr) root->val += root->right->val;
    new_root->val = new_root->priority + new_root->right->val;
    if(new_root->left != nullptr) new_root->val += new_root->left->val;
    return new_root;
  }

  Node * rot_left(Node *root) {
    if(root->right == nullptr){
      return nullptr;
    }
    Node * new_root = root->right;
    root->right = new_root->left;
    new_root->left = root;
    //now update val
    root->val = root->priority;
    if(root->left != nullptr) root->val += root->left->val;
    if(root->right != nullptr) root->val += root->right->val;
    new_root->val = new_root->priority + new_root->left->val;
    if(new_root->right != nullptr) new_root->val += new_root->right->val;
    return new_root;
  }

  Node * ins(Node *root, Node *to_insert) {
    if(root->key > to_insert->key) {
      if(root->left == nullptr){
        root->left=to_insert;
      }
      else {
        root->left = ins(root->left, to_insert);
      }
      if(root->priority < root->left->priority) {
        return rot_right(root);
      }
      root->val += to_insert->priority;
      return root;
    }
    else if (root->key < to_insert->key) {
      if(root->right == nullptr){
        root->right=to_insert;
      }
      else {
        root->right = ins(root->right, to_insert);
      }
      if(root->priority < root->right->priority) {
        return rot_left(root);
      }
      root->val += to_insert->priority;
      return root;
    }
    return root;
  }

  Node * inc(Node *curr, int key, int delta){
    if(curr == nullptr ) return nullptr;
    if(curr->key > key){
      curr->left = inc(curr->left, key, delta);
      if(curr->priority < curr->left->priority) {
        return rot_right(curr);
      }
      curr->val += delta;
      return curr;
    }
    else if(curr->key <key) {
      curr->right = inc(curr->right, key, delta);
      if(curr->priority < curr->right->priority) {
        return rot_left(curr);
      }
      curr->val += delta;
      return curr;
    }
    else {
      curr->priority += delta;
      curr->val +=delta;
      return curr;
    }
  }

  Node * pop_it(Node *left, Node *right){
    if (left == nullptr){
      return right;
    }
    if(right == nullptr){
      return left;
    }
    Node * new_root = nullptr;
    if(left->priority > right->priority){
      new_root = left;
      if(left->right != nullptr) left->val -= left->right->val;
      left->right = pop_it(left->right, right);
      if(left->right != nullptr) left->val += left->right->val;
    }
    else{
      new_root = right;
      if(right->left != nullptr) right->val -= right->left->val;
      right->left = pop_it(left, right->left);
      if(right->left != nullptr) right->val += right->left->val;
    }
    return new_root;
  }

public:
  Treap() : root(nullptr), node_count(0) {}
  ~Treap() { destroy(root); }

  void insert(int key, int priority) {
    /* TODO */
    Node * to_insert = new Node(key, priority);
    if(root == nullptr){
      root=to_insert;
    }
    else {
      root = ins(root, to_insert);
    }
    //std::cout<<"inserted successfully"<<std::endl;
  }

  int contains(int key) {
    /* TODO */
    Node * curr=root;
    while(curr!=nullptr) {
      if(curr->key > key) {
        curr = curr->left;
      }
      else if(curr->key < key) {
        curr = curr->right;
      }
      else {
        return curr->priority;
      }
    }
    return -1;
  }

  void increase(int key, int delta) {
    /* TODO */
    root = inc(root, key, delta);
  }

  int get(int key) {
    /* TODO */
    Node * curr=root;
    while(curr!=nullptr) {
      if(curr->key > key) {
        curr = curr->left;
      }
      else if(curr->key < key) {
        curr = curr->right;
      }
      else {
        return curr->val;
      }
    }
    return -1;
  }

  int pop() {
    /* TODO */
    if(root == nullptr) return -1;
    int popped = root->priority;
    root = pop_it(root->left, root->right);
    return popped;
  }

  int size() { return node_count; }

  std::string print() { return recursivePrint(root); }
};

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;

  Treap treap;
  for (int i = 0; i < q; i++) {
    std::string op;
    std::cin >> op;
    if (op == "insert") {
      int key, priority;
      std::cin >> key >> priority;
      treap.insert(key, priority);
    } else if (op == "search") {
      int key;
      std::cin >> key;
      std::cout << treap.contains(key) << '\n';
    } else if (op == "increase") {
      int key, delta;
      std::cin >> key >> delta;
      treap.increase(key, delta);
    } else if (op == "get") {
      int key;
      std::cin >> key;
      std::cout << treap.get(key) << '\n';
    } else if (op == "pop") {
      std::cout << treap.pop() << '\n';
    } else if (op == "print") {
      std::cout << treap.print() << '\n';
    }
  }
  return 0;
}
