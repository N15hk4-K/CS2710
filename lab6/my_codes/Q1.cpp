#include <iostream>
#include <string>
#include <vector>
#include <queue>

using namespace std;


// Represents each node in the tree
class TreeNode {
      private:
          string data;
          bool isDirectory;
          vector<TreeNode*> children;

      public:
          void setData(string value); 
          void setIsDirectory(bool isDirVal);
          string getData();
          bool getIsDirectory();
          void addChild(TreeNode* node);
          vector <TreeNode*> getChildren();
          //mycode
          TreeNode* ischild(string name);
          void rem_child(string name);
};

//mine
struct pare {
    TreeNode * parent;
    TreeNode * curr;
};

// Represents tree as a whole
class Tree {
      private:
          TreeNode* root;
      public:
          void init();
          TreeNode* createNode(string value, bool isDirVal);
          //my code
          void makeRoot(TreeNode* new_root);
          TreeNode* isroot(string name);
          pare find_path();
          void delete_tree();
};

// =======================================================================
// ====================== NEED NOT MODIFY THIS PART ======================
// =======================================================================
void TreeNode::setData(string value) {
	data = value;
}

string TreeNode::getData() {
	return data;
}

void TreeNode::setIsDirectory(bool value) {
        isDirectory = value;
    }

bool TreeNode::getIsDirectory() {
    return isDirectory;
}

vector<TreeNode*> TreeNode::getChildren() {
	return children;
}

void TreeNode::addChild(TreeNode* node) {
	children.push_back(node);
}

void Tree::init() {
    root = nullptr;
}

TreeNode* Tree::createNode(string value, bool isDirVal) {
    TreeNode *node = new TreeNode();
    node->setData(value);
    node->setIsDirectory(isDirVal);

    return node;
}

// ======================================================================
// ======================================================================

// ==================== YOUR CMD SPECIFIC IMPLEMENTATION=================

void Tree::makeRoot(TreeNode* new_root){
    if(new_root==NULL) root=NULL;
    if(root!=NULL){
        new_root->addChild(root);
    }
    root=new_root;
    cout<<"ROOT set to "<<root->getData()<<endl; 
}

TreeNode* Tree::isroot(string name){
    if(root->getData()==name){
        return root;
    }
    else{
        return NULL;
    }
}

TreeNode* TreeNode::ischild(string name){
    if (isDirectory==0) return NULL; 
    for(int i=0; i<children.size(); i++){
        if(children[i]->getData()==name){
            return children[i];
        }
    }
    return NULL;
}

void TreeNode::rem_child(string name){
    for(int i=0; i<children.size(); i++){
        if(children[i]->getData()==name){
            children.erase(children.begin()+i);
        }
    }
}

void levelOrder(TreeNode *temp_root) {
    queue<TreeNode*> order;
    order.push(temp_root);
    while(!order.empty()){
        TreeNode *top=order.front();
        order.pop();
        if(top->getIsDirectory()){
            vector<TreeNode*> its_children = top->getChildren();
            if(!its_children.empty()){
                for(int i=0; i<its_children.size(); i++){
                    order.push(its_children[i]);
                }
            }
        }
        cout<<top->getData()<<" ";
    }
    cout<<endl;
}

pare Tree::find_path(){
    string path;
    cin>>path;
    int flag=0;
    if(root->getData()!=path){
        flag=1;
    }
    TreeNode * prev_parent=NULL;
    TreeNode * curr_parent=root;
    TreeNode * potential_parent;
    if(curr_parent){
        cin>>path;
        while(path!="$"){
            if (flag!=1){
                potential_parent=curr_parent->ischild(path);
                if(potential_parent){
                    prev_parent=curr_parent;
                    curr_parent=potential_parent;
                }
                else{
                    flag=1;
                }
            }
            cin>>path;
        }
    }
    if(flag==1) {
        pare result={NULL,NULL};
        return result;
    }
    pare result={prev_parent, curr_parent};
    return result;
}

void print_children(TreeNode * curr) {
    vector<TreeNode*> its_children = curr->getChildren();
    if(!its_children.empty()){
        for(int i=0; i<its_children.size(); i++){
            cout<<its_children[i]->getData()<<" ";
        }
    }
    cout<<endl;
}

void rem_tree(TreeNode * curr) {
    if(curr->getIsDirectory()){
        vector<TreeNode*> children=curr->getChildren();
        for(int i=0; i<children.size(); i++){
            rem_tree(children[i]);
        }
    }
    cout<<"Node "<<curr->getData()<<" deleted"<<endl;
    delete curr;
    curr=NULL;
    return;
}

void Tree::delete_tree(){
    rem_tree(root);
    root=NULL;
}

string search(TreeNode* curr, string name) {
    if(curr->getIsDirectory()==0){
        return "false";
    }
    vector<TreeNode*> children=curr->getChildren();
    for(int i=0; i<children.size(); i++){
        if(children[i]->getData()==name) return "true";
        else if(children[i]->getIsDirectory()){
            if(search(children[i], name)=="true") return "true";
        }
    }
    return "false"; 
}

// Main
int main() {
    Tree T; T.init();
    int N;
    cin>>N;
    string command;
    while(N--){
        cin>>command;
        if(command=="MKROOT"){
            string folder_name;
            cin>>folder_name;
            TreeNode* root = T.createNode(folder_name,1);
            T.makeRoot(root);
        }
        else if(command=="MKDIR"){
            pare res=T.find_path();
            TreeNode *path=res.curr;
            string folder_name;
            cin>>folder_name;
            TreeNode *new_folder=T.createNode(folder_name,1);
            if(path && path->getIsDirectory()) {
                path->addChild(new_folder);
                cout<<"Folder "<<folder_name<<" created under "<<path->getData()<<endl;
            }
            else{
                cout<<"Error: Unsupported operand for MKDIR"<<endl;
            }
        }
        else if(command=="TOUCH"){
            pare res=T.find_path();
            TreeNode *path=res.curr;
            string file_name;
            cin>>file_name;
            TreeNode *new_file=T.createNode(file_name,0);
            if(path && path->getIsDirectory()){
                path->addChild(new_file);
                cout<<"File "<<file_name<<" created under "<<path->getData()<<endl;
            }
            else{
                cout<<"Error: Unsupported operand for TOUCH"<<endl;
            }
        }
        else if(command=="LS"){
            pare path=T.find_path();
            if(path.curr && path.curr->getIsDirectory()){
                print_children(path.curr);
            }
            else{
                cout<<"Error: Unsupported operand for LS"<<endl;
            }
        }
        else if(command=="RM"){
            pare path = T.find_path();
            if(path.parent==NULL){
                T.makeRoot(NULL);
            }
            else{
                (path.parent)->rem_child(path.curr->getData());
            }
            if(path.curr) {
                rem_tree(path.curr);
            }
            else cout<<"Error: Unsupported operand for RM"<<endl;
        }
        else if(command=="FIND"){
            pare path=T.find_path();
            string name;
            cin>>name;
            if(path.curr && (path.curr)->getIsDirectory()){
                string res = search(path.curr, name);
                cout<<res<<endl;
            }
            else{
                cout<<"Error: Unsupported operand for FIND"<<endl;
            }
        }
        else if(command=="LVLORDER"){
            pare result = T.find_path();
            TreeNode * curr_parent = result.curr;
            if(curr_parent){
                levelOrder(curr_parent);
            }
            else{
                cout<<"Error: Unsupported operand for LVLORDER"<<endl;
            }
        }
    }
    T.delete_tree();
}