#include <iostream>
#include <stack>
using namespace std;

int main() {
    // Code here
    int n;
    cin>>n;
    int heights[n];
    for(int i=0; i<n; i++){
        cin>>heights[i];
    }
    stack<int> helper;
    //cout<<helper.size()<<endl;
    int count[n];
    int j;
    //cout<<"hi"<<endl;
    for(j=n-1; j>0; j--){
        count[j]=helper.size();
        while(!helper.empty() && heights[j]>=helper.top()){
            helper.pop();
        }
        helper.push(heights[j]);
        //cout<<helper.top()<<endl;
    }
    count[0]=helper.size();
    for(j=0; j<n; j++){
        cout<<count[j]<<" ";
    }
    cout<<endl;
    return 0;
}
