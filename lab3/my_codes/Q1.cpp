#include <iostream>
#include <string>
using namespace std;

struct Node{
    int value;
    string text;
    Node* next;
};

struct the_ll{
    Node* head;
    int size;
};

void merge_it(Node** llhead1, Node** llhead2){
    Node* curr1=*llhead1;
    Node* prev1=NULL;
    Node* curr2=*llhead2;
    while(curr1!=NULL && curr2!=NULL){
        if(curr1->value > curr2->value){
            if(prev1==NULL){
                *llhead1=curr2;
                curr2=curr2->next;
                (*llhead1)->next=curr1;
                prev1=*llhead1;
            }
            else{
                prev1->next=curr2;
                curr2=curr2->next;
                prev1=prev1->next;
                prev1->next=curr1;
            }
        }
        else{
            prev1=curr1;
            curr1=curr1->next;
        }
    }
    if(curr2!=NULL){
        prev1->next=curr2;
    }
    return;
}

void merge_sort(Node** llhead, int size){
    if(size>1){
        Node* curr=*llhead;
        Node* prev;
        for(int i=0; i<size/2; i++){
            prev=curr;
            curr=curr->next;
        }
        prev->next=NULL;
        //cout<<"hi"<<endl;
        merge_sort(llhead, size/2);
        merge_sort(&curr, size-size/2);
        //cout<<"hi"<<endl;
        merge_it(llhead, &curr);
    }
    return;
}

int main() {
    // Code here
    the_ll* my_ll=new the_ll;
    my_ll->head=new Node;
    my_ll->head->next=NULL;
    my_ll->size=0;
    int Q;
    cin>>Q;
    string command;
    while(Q--){
        cin>>command;
        if(command=="ADD"){
            int val;
            string text;
            cin>>val>>text;
            Node* newbie=new Node;
            newbie->value=val;
            newbie->text=text;
            newbie->next=NULL;
            Node* curr=my_ll->head->next;
            if(curr==NULL){
                my_ll->head->next=newbie;
            }
            else{
                while(curr->next!=NULL){
                    curr=curr->next;
                }
                curr->next=newbie;
            }
            my_ll->size++;

        }
        else if(command=="SORT"){
            merge_sort(&(my_ll->head->next),my_ll->size);
        }
        else if(command=="PRINT"){
            Node* curr;
            curr=my_ll->head->next;
            if(curr==NULL){
                cout<<"EMPTY"<<endl;
            }
            else{
                while(curr!=NULL){
                    cout<<curr->value<<':'<<curr->text<<" ";
                    curr=curr->next;
                }
                cout<<endl;
            }
        }
    }
    return 0;
}
