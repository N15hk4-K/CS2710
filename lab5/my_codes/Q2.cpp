#include<string>
#include<iostream>
using namespace std;

struct Visitor {
    string name;   // visitor's name
    int id;        // unique identifier of the visitor
};

// You are free to create any additional helper methods in the class
class EntryLine {
private:
    Visitor* arr;
    int capacity;
    int count;
    int front;
    int rear;

public:
    // Function to initialize the circular queue with capacity 4
    void init() {
        arr= new Visitor[4];
        capacity=4;
        count=0;
        front=0;
        rear=-1;
    }

    // Function to clean up allocated memory
    void destroy() {
        delete[] arr;
    }

    // Adds a new visitor to the rear and handles growth
    void add(string name, int id) {
        rear=(rear+1)%capacity;
        arr[rear].name=name;
        arr[rear].id=id;
        count++;
        cout<<arr[rear].name<<" joined the line"<<endl;
        if(count==capacity){
            //grow
            Visitor* new_arr= new Visitor[capacity*2];
            int index=0;
            while(front!=rear){
                new_arr[index]=arr[front];
                front=(front+1)%capacity;
                index++;
            }
            new_arr[index]=arr[front];
            capacity*=2;
            Visitor* old_arr=arr;
            arr=new_arr;
            delete[] old_arr;
            front=0;
            rear=index;
        }
        return;
    }

    // Prints the current number of visitors in the EntryLine
    void size() {
        cout<<count<<endl;
        return;
    }

    // Prints the current capacity of the array
    void print_capacity() {
        cout<<capacity<<endl;
        return;
    }
    
    // Removes the front visitor and handles shrinking
    void enter() {
        if(count==0){
            cout<<"Line is empty"<<endl;
            return;
        }
        cout<<arr[front].name<<" entered successfully"<<endl;
        front=(front+1)%capacity;
        count--;
        if(count<capacity/4 && capacity/2 >= 4){
            //shrink
            Visitor* new_arr= new Visitor[capacity/2];
            int index=0;
            while(front!=rear){
                new_arr[index]=arr[front];
                front=(front+1)%capacity;
                index++;
            }
            new_arr[index]=arr[front];
            capacity/=2;
            Visitor* old_arr=arr;
            arr=new_arr;
            delete[] old_arr;
            front=0;
            rear=index;
        }
    }

    // Prints all visitors from front to rear
    void print() {
        if(count==0){
            cout<<"Line is empty"<<endl;
            return;
        }
        int index=front;
        while(index!=rear){
            cout<<arr[index].id<<" "<<arr[index].name<<endl;
            index=(index+1)%capacity;
        }
        cout<<arr[index].id<<" "<<arr[index].name<<endl;
        return;
    }
};

int main() {
    int q;
    cin>>q;
    EntryLine concert;
    concert.init();
    string query;
    while(q--){
        cin>>query;
        if(query=="add"){
            string name;
            int id;
            cin>>name>>id;
            concert.add(name,id);
        }
        else if(query=="size"){
            concert.size();
        }
        else if(query=="capacity"){
            concert.print_capacity();
        }
        else if(query=="enter"){
            concert.enter();
        }
        else if(query=="print"){
            concert.print();
        }
    }
    concert.destroy();
    return 0;
}