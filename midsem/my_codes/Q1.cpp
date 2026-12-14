#include <iostream>
#include <string>

using namespace std;

struct Node {
    int val;
    Node* next;
    //Node(int v) : val(v), next(nullptr) {}
};

class my_stack{
    private:
        Node * head;
        int size;
    public:
        void init(){
            head=NULL;
            size=0;
        }
        void push(int value){
            Node * new_val=new Node;
            new_val->val=value;
            new_val->next=head;
            head=new_val;
            size++;
        }
        int pop(){
            if(head==NULL){
                return -1;
            }
            int popped=head->val;
            Node * to_del =head;
            head=head->next;
            delete to_del;
            size--;
            return popped;
        }
        void pull(int k){
            if(k>size){
                cout<<"INVALID"<<endl;
                return;
            }
            Node* curr=head;
            Node* prev=NULL;
            while(--k){
                prev=curr;
                curr=curr->next;
            }
            if(prev==NULL) return;
            prev->next=curr->next;
            curr->next=head;
            head=curr;
        }
        void rev(int k){
            if(k>size){
                cout<<"INVALID"<<endl;
                return;
            }
            Node * new_head=head;
            Node * curr=head;
            Node * next=curr->next;
            while(--k && next!=NULL){
                curr->next=next->next;
                next->next=new_head;
                new_head=next;
                next=curr->next;
            }
            head=new_head;
        }
        void print(){
            if(head==NULL){
                cout<<"EMPTY"<<endl;
                return;
            }
            Node * curr=head;
            while(curr!=NULL){
                cout<<curr->val<<" ";
                curr=curr->next;
            }
            cout<<endl;
            return;
        }
        void delete_stack(){
            if(head==NULL) return;
            Node * to_del;
            while(head!=NULL){
                to_del=head;
                head=head->next;
                delete to_del;
            }
            size=0;
            return;
        }
};

int main() {
    int N;
    cin>>N;
    my_stack S;
    S.init();
    string cmd;
    while(N--){
        cin>>cmd;
        if(cmd=="push"){
            int k;
            cin>>k;
            S.push(k);
        }
        else if(cmd=="pop"){
            int popped=S.pop();
            if(popped==-1){
                cout<<"EMPTY"<<endl;
            }
            else{
                cout<<popped<<endl;
            }
        }
        else if(cmd=="pull"){
            int k;
            cin>>k;
            S.pull(k);
        }
        else if(cmd=="rev"){
            int k;
            cin>>k;
            S.rev(k);
        }
        else if(cmd=="print"){
            S.print();
        }
    }
    S.delete_stack();
    return 0;
}