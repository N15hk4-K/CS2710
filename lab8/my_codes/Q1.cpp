#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <cassert>
using namespace std;

class MinMaxHeap{
private:
    vector<int> heap{0}; // Index 0 is unused; root is at index 1.

    int size(){ return static_cast<int>(heap.size()) - 1; }

    int parent(int i){ return i / 2; }
    int grandparent(int i){ return i / 4; }
    int leftChild(int i) { return 2 * i; }
    int rightChild(int i) { return 2 * i + 1; }

    bool isMinLevel(int i){
        if(i <= 0){
            assert(false && "log cannot take -ve arguments");
        }
        int log_val =  static_cast<int>(log2(i));
        return ((log_val % 2) == 0);
    }


    void percolateUpMin(int i){
        // TODO: Restore ordering upward among min levels.
        if(i==1) return;
        int gp=grandparent(i);
        if(heap[i]>=heap[gp]) return;
        else{
            int temp=heap[i];
            heap[i]=heap[gp];
            heap[gp]=temp;
            percolateUpMin(gp);
        }
    }

    void percolateUpMax(int i){
        // TODO: Restore ordering upward among max levels.
        if(i==2 || i==3) return;
        int gp=grandparent(i);
        if(heap[i]<=heap[gp]) return;
        else{
            int temp=heap[i];
            heap[i]=heap[gp];
            heap[gp]=temp;
            percolateUpMax(gp);
        }
    }

    void percolateUp(int i){
        // TODO: Handle the parent relationship and choose the correct helper.
        if(i==1) return;
        int p=parent(i);
        if(isMinLevel(i)){
            if(heap[p]<heap[i]){
                int temp=heap[i];
                heap[i]=heap[p];
                heap[p]=temp;
                percolateUpMax(p);
            }
            else percolateUpMin(i);
        }
        else{
            if(heap[p]>heap[i]){
                int temp=heap[i];
                heap[i]=heap[p];
                heap[p]=temp;
                percolateUpMin(p);
            }
            else percolateUpMax(i);
        }
    }

    void percolateDownMin(int i){
        // TODO: Restore ordering downward from a min-level node.
        int l=leftChild(i);
        int r=rightChild(i);
        if(l>size()) return;
        int smaller=l;
        if(r<=size() && heap[r]<heap[smaller]) smaller = r;
        if(leftChild(l)<=size() && heap[leftChild(l)]<heap[smaller]) smaller=leftChild(l);
        if(rightChild(l)<=size() && heap[rightChild(l)]<heap[smaller]) smaller=rightChild(l);
        if(leftChild(r)<=size() && heap[leftChild(r)]<heap[smaller]) smaller=leftChild(r);
        if(rightChild(r)<=size() && heap[rightChild(r)]<heap[smaller]) smaller=rightChild(r);
        if(heap[smaller]<heap[i]){
            if (smaller==l || smaller == r){
                int temp=heap[i];
                heap[i]=heap[smaller];
                heap[smaller]=temp;
            }
            else{
                int temp=heap[i];
                heap[i]=heap[smaller];
                heap[smaller]=temp;
                if(heap[smaller]>heap[parent(smaller)]){
                    int temp=heap[smaller];
                    heap[smaller]=heap[parent(smaller)];
                    heap[parent(smaller)]=temp;
                }
                percolateDownMin(smaller);
            }
        }
        return;
    }

    void percolateDownMax(int i){
        // TODO: Restore ordering downward from a max-level node.
        int l=leftChild(i);
        int r=rightChild(i);
        if(l>size()) return;
        int greater=l;
        if(r<=size() && heap[r]>heap[greater]) greater = r;
        if(leftChild(l)<=size() && heap[leftChild(l)]>heap[greater]) greater=leftChild(l);
        if(rightChild(l)<=size() && heap[rightChild(l)]>heap[greater]) greater=rightChild(l);
        if(leftChild(r)<=size() && heap[leftChild(r)]>heap[greater]) greater=leftChild(r);
        if(rightChild(r)<=size() && heap[rightChild(r)]>heap[greater]) greater=rightChild(r);
        if(heap[greater]>heap[i]){
            if (greater==l || greater == r){
                int temp=heap[i];
                heap[i]=heap[greater];
                heap[greater]=temp;
            }
            else{
                int temp=heap[i];
                heap[i]=heap[greater];
                heap[greater]=temp;
                if(heap[greater]<heap[parent(greater)]){
                    int temp=heap[greater];
                    heap[greater]=heap[parent(greater)];
                    heap[parent(greater)]=temp;
                }
                percolateDownMax(greater);
            }
        }
        return;
    }

    void percolateDown(int i){
        // TODO: Dispatch according to the level of i.
        if(isMinLevel(i)) percolateDownMin(i);
        else percolateDownMax(i);
    }

    void buildHeap(){
        // TODO: construct the heap bottom-up in O(n).
        for(int i=1; i<=size(); i++){
            percolateDown(i);
        }
    }

public:
    void build(vector<int>& arr){
        heap.clear();
        heap.push_back(0);
        for (auto x : arr)
            heap.push_back(x);

        buildHeap();
    }

    void insert(int element){
        // TODO: Insert x and restore the heap in O(log n).
        heap.push_back(element);
        percolateUp(this->size());
        //cout<<this->size();
    }

    int findMin(){
        // TODO: Return the minimum in O(1).
        return heap[1];
    }

    int findMax(){
        // TODO: Return the maximum in O(1);
        if(this->size()<=2) return heap[1];
        return ((heap[2]>=heap[3])?heap[2]:heap[3]);
    }

    int deleteMin(){
        // TODO: Remove and return the minimum in O(log n).
        int res=findMin();
        int last=heap.back();
        heap.pop_back();
        heap[1]= last;
        percolateDown(1);
        return res;
    }

    int deleteMax(){
        // TODO: Remove and return the maximum in O(log n).
        int res=findMax();
        int last =heap.back();
        heap.pop_back();
        int i= res==heap[2]?2:3;
        heap[i]=last;
        percolateDown(i);
        return res;
    }

    void printHeap(){
        for (int i = 1; i <= size(); i++){
            cout << heap[i] << " ";
        }
        cout << '\n';
    }
};

int main(){
    int n;
    cin>>n;
    int temp;
    vector<int> input_arr;
    for(int i=0; i<n; i++){
        cin>>temp;
        input_arr.push_back(temp);
    }
    MinMaxHeap the_heap;
    if(n!=0) the_heap.build(input_arr);
    int q;
    cin>>q;
    string ops;
    while(q--){
        cin>>ops;
        if(ops=="insert"){
            int x;
            cin>>x;
            the_heap.insert(x);
        }
        else if(ops=="findMin"){
            cout<<the_heap.findMin()<<endl;
        }
        else if(ops=="findMax"){
            cout<<the_heap.findMax()<<endl;
        }
        else if(ops=="deleteMin"){
            cout<<the_heap.deleteMin()<<endl;
        }
        else if(ops=="deleteMax"){
            cout<<the_heap.deleteMax()<<endl;
        }
        else if(ops=="print"){
            the_heap.printHeap();
        }
    }
    return 0;
}
