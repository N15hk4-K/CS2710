#include <iostream>
#include <vector>

using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};


void flatten(TreeNode* root) {
    // TODO: Implement in-place binary tree flattening
    //cout<<"flattening at "<<root->val<<endl;
    if(root->left!=nullptr) {
        flatten(root->left);
        TreeNode * the_right = root->right;
        root->right = root->left;
        root->left = nullptr;
        if(the_right == nullptr) {
            return;
        }
        flatten(the_right);
        TreeNode * curr = root->right;
        while(curr->right!=nullptr){
            curr = curr->right;
        }
        curr->right = the_right;
    }
    else{
        if(root->right!=nullptr){
            flatten(root->right);
        }
    }
    return;
}

int main() {
    int n;
    if (!(cin >> n) || n <= 0) {
        cout << "EMPTY\n";
        return 0;
    }

    // Node 1 is always the root of the tree
    vector<TreeNode*> nodes(n + 1);
    vector<pair<int, int>> adj(n + 1);
    for (int i = 1; i <= n; i++) {
        int val, l, r;
        cin >> val >> l >> r;
        nodes[i] = new TreeNode(val);
        adj[i] = {l, r};
    }

    for (int i = 1; i <= n; i++) {
        if (adj[i].first > 0 && adj[i].first <= n) {
            nodes[i]->left = nodes[adj[i].first];
        }
        if (adj[i].second > 0 && adj[i].second <= n) {
            nodes[i]->right = nodes[adj[i].second];
        }
    }

    TreeNode* root = nodes[1];

    flatten(root);

    if (root == nullptr) {
        cout << "EMPTY\n";
        return 0;
    }

    // Verification of left pointers and printing values along right pointers
    TreeNode* curr = root;
    bool has_invalid_left = false;
    bool first = true;
    int count = 0;

    while (curr != nullptr) {
        if (curr->left != nullptr) {
            has_invalid_left = true;
        }
        if (!first) cout << " ";
        cout << curr->val;
        first = false;
        curr = curr->right;
        count++;
        if (count > n) {
            // Cycle detected
            break;
        }
    }
    cout << "\n";

    if (has_invalid_left) {
        cout << "INVALID_LEFT_POINTER\n";
    }

    return 0;
}
