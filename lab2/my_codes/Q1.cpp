#include <iostream>
#include <string>
using namespace std;

struct Node{
  long long trackId;
  Node* next;
};

struct TrackList{
  Node* head;
  int size;
};

void splice(TrackList* track_list, int pos, long long id){
  
  Node* curr=track_list->head;
  Node* prev=NULL;
  while(--pos){
    prev=curr;
    curr=curr->next;
  }
  Node* newbie=new Node;
  newbie->trackId=id;
  newbie->next=curr;
  track_list->size++;
  if(prev==NULL){
    track_list->head=newbie;
    return;
  }
  prev->next=newbie;
  return;
}

void mute(TrackList* track_list, int pos){
  Node* curr=track_list->head;
  Node* prev=NULL;
  while(--pos){
    prev=curr;
    curr=curr->next;
  }
  if(prev==NULL){
    track_list->head=curr->next;
  }
  else{
    prev->next=curr->next;
  }
  track_list->size--;
  delete curr;
  return;
}

void swap_tracks(TrackList* track_list, int pos){
  Node* curr=track_list->head;
  Node* prev=NULL;
  Node* next=curr->next;
  while(--pos){
    prev=curr;
    curr=curr->next;
    next=next->next;
  }
  //cout<<"hi"<<endl;
  curr->next=next->next;
  next->next=curr;
  if(prev==NULL){
    track_list->head=next;
  }
  else{
    prev->next=next;
  }
  return;
}

int main() {
  int N;
  cin >> N;
  //cout << "HI"<<endl;
  //creating the initial N-length tracklist
  TrackList* trac_list=new TrackList;
  //cout<<"HI"<<endl;
  trac_list->head=new Node;
  Node* curr=trac_list->head;
  trac_list->size=N;
  //cout<<"HI"<<endl;
  for(int i=0; i<N; i++){
    cin>>curr->trackId;
    if(i!=N-1){
      curr->next=new Node;
      curr=curr->next;
    }
  }

  int Q;
  cin>>Q;

  string command;
  //taking and processing the Q operations
  for(int i=0; i<Q; i++){
    cin>>command;
    if(command=="SPLICE"){
      int pos;
      long long the_id; //first correction - (outside lab)
      cin>>pos>>the_id;
      if(pos>=1 && pos <=trac_list->size+1){
	      //add the new track;
	      splice(trac_list,pos,the_id);
      }
    }
    else if(command=="MUTE"){
      int pos;
      cin>>pos;
      if(pos>=1 && pos<=trac_list->size){
	      //delete the track at position pos
	      mute(trac_list,pos);
      }
    }
    else if(command=="SWAP"){
      int pos;
      cin>>pos;
      if(pos>=1 && pos<trac_list->size){
	      //swap the tracks at pos and pos+1
	      swap_tracks(trac_list,pos); //second correction - (outside lab)
      }
    }
    else{
      continue;
    }
  }

  //print the final tracklist
  curr=trac_list->head;
  Node* to_delete;
  while(curr!=NULL){
    cout<<curr->trackId<<" ";
    to_delete=curr;
    curr=curr->next;
    delete to_delete;
  }
  cout<<"\n";

  //now we need to free the tracklist
  delete trac_list;
    return 0;
}
