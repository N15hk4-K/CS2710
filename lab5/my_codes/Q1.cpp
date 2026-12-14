#include <iostream>
#include <queue>
using namespace std;

int main() {
    // Code here
    int n;
    int k;
    cin>>n>>k;
    queue<int> circle;
    for(int i=1; i<=n; i++){
        circle.push(i);
    }
    while(circle.size()!=1){
        for(int i=0; i<k-1; i++){
            int val=circle.front();
            circle.pop();
            circle.push(val);
        }
        cout<<circle.front()<<" ";
        circle.pop();
    }
    cout<<endl;
    cout<<"Winner: "<<circle.front()<<endl;
    return 0;
}
