#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stack>

using namespace std;

struct Transaction {
    int idx;
    char op;
    int val;
};

int main() {
    int M;
    int C;
    int N;
    cin>>M>>C>>N;
    vector<int> DATA;
    for(int i=0; i<M; i++){
        DATA.push_back(i);
    }
    queue<Transaction> trans_buffer;
    stack<vector<int>> snap_stack;
    string the_op;
    while(N--){
        cin>>the_op;
        if(the_op=="add"){
            int idx, val;
            char op;
            cin>>idx>>op>>val;
            if(trans_buffer.size()==C){
                cout<<"BUFFER_FULL"<<endl;
            }
            else{
                Transaction newTrans={idx,op,val};
                trans_buffer.push(newTrans);
            }
        }
        else if(the_op=="commit"){
            int k;
            cin>>k;
            vector<int> copy=DATA;
            snap_stack.push(copy);
            while(k--){
                if(trans_buffer.empty()){
                    cout<<"COMMIT_FAILED"<<endl;
                    DATA=snap_stack.top();
                    snap_stack.pop();
                    break;
                }
                else{
                    Transaction to_do= trans_buffer.front();
                    trans_buffer.pop();
                    if(to_do.op=='+'){
                        DATA[to_do.idx]=DATA[to_do.idx]+ to_do.val;
                    }
                    else if(to_do.op=='-'){
                        DATA[to_do.idx]=DATA[to_do.idx]-to_do.val;
                    }
                    else if(to_do.op=='*'){
                        DATA[to_do.idx]=DATA[to_do.idx]*to_do.val;
                    }
                }
            }
        }
        else if(the_op=="rollback"){
            if(snap_stack.empty()){
                cout<<"NO_SNAPSHOTS"<<endl;
            }
            else{
                DATA=snap_stack.top();
                snap_stack.pop();
            }
        }
        else if(the_op=="print"){
            for(int i=0; i<M; i++){
                cout<<DATA[i]<<" ";
            }
            cout<<endl;
        }
    }
    return 0;
}
