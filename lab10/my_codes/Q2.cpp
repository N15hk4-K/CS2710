#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
using namespace std;

int main() {
    int W, q;
    cin>>W>>q;
    queue<int> recent_log;
    unordered_map<int, int> freq;
    int distinct=0;
    string command;
    while(q--){
        cin>>command;
        if(command=="LOGIN"){
            int x;
            cin>>x;
            if(recent_log.size()==W){
                int first=recent_log.front();
                recent_log.pop();
                freq[first]--;
                if(freq[first]==0){
                    distinct--;
                }
            }
            recent_log.push(x);
            freq[x]++;
            if(freq[x]==1) distinct++;
        }
        else if(command=="COUNT") {
            int x;
            cin>>x;
            auto it=freq.find(x);
            if(it!=freq.end()){
                cout<<it->second<<endl;
            }else{
                cout<<0<<endl;
            }
        }
        else if(command=="DISTINCT") {
            cout<<distinct<<endl;;
        }
    }
}
