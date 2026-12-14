#include <iostream>
using namespace std;

int main() {
    // Code here
    int n;
    cin>>n;
    int heights[n];
    for(int i=0; i<n; i++){
        cin>>heights[i];
    }
    int max=0;
    int count=0;
    for(int i=1; i<n; i++){
        if(heights[i]>max){
            max=heights[i];
            count++;
        }
    }
    cout<<count<<endl;
    return 0;
}
