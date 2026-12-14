#include <iostream>
#include <queue>
#include <functional>
#include <string>
using namespace std;

struct Node{
    char ch;        // character (meaningful only for leaves)
    int weight;
    char min_char;   // smallest character among the leaves in this subtree
    int id;
    Node* left;
    Node* right;
    Node* parent;

    Node(char ch, int weight, char min_char, Node* left, Node* right){
        this->ch = ch;
        this->weight = weight;
        this->min_char = min_char;
        this->id = -1;
        this->left = left;
        this->right = right;
        this->parent = nullptr;
    }

    bool isLeaf(){
        return left == nullptr && right == nullptr;
    }
};

class CompareNode {
    public:
    bool operator()(const Node* a, const Node* b) const{
        if(a->weight!=b->weight){
            return a->weight > b->weight;
        }
        return a->min_char > b->min_char;
    }
};

class HuffmanTree{
private:
    Node* root;
    /*
    Define your variables and methods here 
    */
    priority_queue<Node*, vector<Node*>, CompareNode> nodeq ;

    int calc_cost(Node* curr){
        if(curr->isLeaf()) return 0;
        return (calc_cost(curr->left)+calc_cost(curr->right)+curr->weight);
    }

    void NeWick(Node* jad){
        if(jad->isLeaf()){
            cout<<jad->ch;
            return;
        }
        cout<<"(";
        NeWick(jad->left);
        cout<<",";
        NeWick(jad->right);
        cout<<")";
    }

    bool find_code(Node * curr, char c, string& code) {
        if (curr->isLeaf()) {
            if (curr->ch==c) {
                return true;
            }
            else return false;
        }
        code.push_back('0');
        if(find_code(curr->left, c, code)) {
            return true;
        }
        code.pop_back();
        code.push_back('1');
        if(find_code(curr->right, c, code)) {
            return true;
        }
        code.pop_back();
        return false;
    }

    Node * find_node(Node *curr, int x) {
        if (curr->isLeaf()) {
            if (curr->id == x) return curr;
            else return NULL;
        }
        if(curr->id ==x ) return curr;
        Node * left_res = find_node(curr->left, x);
        Node * right_res = find_node(curr->right, x);
        if(left_res) return left_res;
        return right_res;
    }

    void rev(Node * curr){
        if(curr->isLeaf()) return;
        Node * temp=curr->left;
        curr->left=curr->right;
        curr->right=temp;
        rev(curr->left);
        rev(curr->right);
    }

    void freenodes(Node * curr){
        if(curr==NULL) return;
        freenodes(curr->left);
        freenodes(curr->right);
        delete curr;
    }

public:
    /*
    Define your variables and methods here 
    */
    //first take all the characters, add them to the queue
    void add_to_tree(char letter, int freq){
        Node* new_node=new Node(letter,freq,letter,nullptr,nullptr);
        nodeq.push(new_node);
    }

    //now make the tree
    void build_tree(){
        if(nodeq.size()<1){
            cout<<"the initial vector is empty"<<endl;
            return;
        } 
        while(nodeq.size()>1){
            Node* a=nodeq.top();
            nodeq.pop();
            Node* b=nodeq.top();
            nodeq.pop();
            Node* parent=new Node(min(a->min_char, b->min_char),a->weight+b->weight,min(a->min_char, b->min_char),a,b);
            a->parent=parent;
            b->parent=parent;
            nodeq.push(parent);
        }
        root=nodeq.top();

        queue<Node *> idq;
        idq.push(root);
        int count=0;
        while(!idq.empty()){
            Node * top=idq.front();
            idq.pop();
            top->id=count;
            if(top->left) idq.push(top->left);
            if(top->right) idq.push(top->right);
            count++;
        }
    }

    int calculate_cost(){
        return calc_cost(root);
    }

    string findcode(char c){
        string code ="";
        if(find_code(root, c, code)) return code;
        return "invalid";
    }

    void swap(int x){
        Node * dnode=find_node(root, x);
        if(dnode ==NULL || dnode->isLeaf()){
            cout<<"invalid"<<endl;
            return;
        }
        Node * temp=dnode->left;
        dnode->left=dnode->right;
        dnode->right=temp;
    }

    void reverse(int x) {
        Node * dnode=find_node(root, x);
        if(dnode ==NULL || dnode->isLeaf()){
            return;
        }
        rev(dnode);
    }

    void rotleft(int x){
        Node *dnode = find_node(root, x);
        if(dnode==NULL || dnode->isLeaf() || dnode->right->isLeaf()) {
            cout<<"invalid"<<endl;
            return;
        }
        Node * to_lift=dnode->right;
        Node * parent=dnode->parent;
        //handling parent
        if(parent->left==dnode) {
            parent->left=to_lift;
            parent->weight = parent->right->weight;
        }
        else {
            parent->right=to_lift;
            parent->weight = parent->left->weight;
        }
        to_lift->parent=parent;
        //handled parent, now interpersonal relationships
        dnode->parent=to_lift;

        dnode->right = to_lift->left;
        dnode->weight = dnode->right->weight;
        to_lift->left->parent = dnode;
        dnode->weight += dnode->left->weight;

        to_lift->left=dnode;
        to_lift->weight = to_lift->right->weight + dnode->weight;
        //parent's weight
        to_lift->parent->weight += to_lift->weight;
    }

    void rotright(int x){
        Node *dnode = find_node(root, x);
        if(dnode==NULL || dnode->isLeaf() || dnode->left->isLeaf()) {
            cout<<"invalid"<<endl;
            return;
        }
        Node * to_lift=dnode->left;
        Node * parent=dnode->parent;
        //handling parent
        if(parent->left==dnode) {
            parent->left=to_lift;
            parent->weight = parent->right->weight;
        }
        else {
            parent->right=to_lift;
            parent->weight = parent->left->weight;
        }
        to_lift->parent=parent;
        //handled parent, now interpersonal relationships
        dnode->parent=to_lift;

        dnode->left=to_lift->right;
        dnode->weight = dnode->left->weight;
        to_lift->right->parent=dnode;
        dnode->weight += dnode->right->weight;

        to_lift->right=dnode;
        to_lift->weight = to_lift->left->weight + dnode->weight;
        //parent's weight
        to_lift->parent->weight += to_lift->weight;
    }

    string decode(string to_decode){
        string ans;
        Node * curr=root;
        for(int i=0; i<to_decode.length(); i++){
            if(to_decode[i]=='0'){
                curr=curr->left;
            }
            else if(to_decode[i]=='1'){
                curr=curr->right;
            }
            else return "invalid";
            if(curr->isLeaf()){
                ans.push_back(curr->ch);
                curr=root;
            }
        }
        if (curr!=root) return "invalid";
        else return ans;
    }

    void newick(){
        NeWick(root);
        cout<<";"<<endl;
        return;
    }

    void freetree(){
        freenodes(root);
        root=NULL;
    }
};

int main(){
    /*
    Fill the driver code here
    */
    int n;
    cin>>n;
    char letter;
    int freq;
    HuffmanTree huffcode;
    while(n--){
        cin>>letter>>freq;
        //process
        huffcode.add_to_tree(letter,freq);
    }
    //now build the tree
    huffcode.build_tree();

    int q;
    cin>>q;
    string command;
    while(q--){
        cin >> command;
        if(command=="newick"){
            huffcode.newick();
        }
        else if(command=="code"){
            char to_find;
            cin>>to_find;
            cout << huffcode.findcode(to_find)<<endl;
        }
        else if(command == "cost"){
            int cost=huffcode.calculate_cost();
            cout<<cost<<endl;
        }
        else if(command == "decode"){
            string to_decode;
            cin>>to_decode;
            cout<<huffcode.decode(to_decode)<<endl;
        }
        else if(command=="swap"){
            int x;
            cin>>x;
            huffcode.swap(x);
        }
        else if(command=="reverse"){
            int x;
            cin>>x;
            huffcode.reverse(x);
        }
        else if(command=="rotateleft"){
            int x;
            cin>>x;
            huffcode.rotleft(x);
        }
        else if(command=="rotateright"){
            int x;
            cin>>x;
            huffcode.rotright(x);
        }
    }
    huffcode.freetree();
}