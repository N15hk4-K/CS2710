#include <iostream>
#include <string>
using namespace std;

struct JamSession;

struct Node{
    int userId;
    Node* next;
    JamSession* groupHead;
};

struct JamSession{
    Node* head;
    Node* tail;
    int size;
};

int main() {
    // Code here
    int N;
    cin>>N;

    //creating the user list
    Node* users[N];
    for(int i=0; i<N; i++){
        users[i]=new Node;
        users[i]->userId=i;
        users[i]->next=NULL;
        users[i]->groupHead=new JamSession;
        users[i]->groupHead->head=users[i];
        users[i]->groupHead->tail=users[i];
        users[i]->groupHead->size=1;
    }

    int Q;
    cin>>Q;

    string query;
    for(int i=0; i<Q; i++){
        cin>>query;
        if(query=="MERGE"){
            int u;
            int v;
            cin>>u>>v;
            if(users[u]->groupHead==users[v]->groupHead){
                continue;
            }
            else{
                JamSession* jamsess1;
                JamSession* jamsess2;
                if(users[u]->groupHead->size>=users[v]->groupHead->size){
                    jamsess1=users[u]->groupHead;
                    jamsess2=users[v]->groupHead;
                }
                else{
                    jamsess1=users[v]->groupHead;
                    jamsess2=users[u]->groupHead;
                }
                jamsess1->tail->next=jamsess2->head;
                jamsess1->size+=jamsess2->size;
                jamsess1->tail=jamsess2->tail;
                Node* small_head=jamsess2->head;
                Node* small_tail=jamsess2->tail;
                while(small_head!=small_tail){
                    small_head->groupHead=jamsess1;
                    small_head=small_head->next;
                }
                small_tail->groupHead=jamsess1;
                delete jamsess2;
            }
        }
        else if(query=="SAME"){
            int u;
            int v;
            cin>>u>>v;
            if(users[u]->groupHead==users[v]->groupHead){
                cout<<"True"<<endl;
            }
            else{
                cout<<"False"<<endl;
            }
        }
        else if(query=="PRINT"){
            int u;
            cin>>u;
            Node* the_head=users[u]->groupHead->head;
            Node* the_tail=users[u]->groupHead->tail;
            while(the_head!=the_tail){
                cout<<the_head->userId<<" ";
                the_head=the_head->next;
            }
            cout<<the_tail->userId<<endl;
        }
        else{
            continue;
        }
    }
    return 0;
}
