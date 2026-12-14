#include <iostream>
#include <stack>
#include <string>
using namespace std;

struct Token {
    bool is_scope_marker;
    string name;
    int value;
};

int main() {
    // Code here
    stack<Token> Scopes;
    stack<Token> helper;
    int depth=0;
    Token first;
    first.is_scope_marker=1;
    Scopes.push(first);
    int N;
    cin>>N;
    string operation;
    while(N--){
        cin>>operation;
        if(operation=="BEGIN"){
            Token marker;
            marker.is_scope_marker=1;
            Scopes.push(marker);
            depth++;
        }
        else if(operation=="END"){
            while(Scopes.top().is_scope_marker!=1){
                Scopes.pop();
            }
            Scopes.pop();
            depth--;
        }
        else if(operation=="DECLARE"){
            Token new_tok;
            new_tok.is_scope_marker=0;
            cin>>new_tok.name>>new_tok.value;
            Scopes.push(new_tok);
        }
        else if(operation=="PRINT"){
            string key;
            cin>>key;
            while(!Scopes.empty() && Scopes.top().name!=key){
                Token temp;
                temp=Scopes.top();
                helper.push(temp);
                Scopes.pop();
            }
            if(Scopes.empty()){
                cout<<"UNDECLARED"<<endl;
            }
            else{
                cout<<Scopes.top().value<<endl;
            }
            while(!helper.empty()){
                Token temp;
                temp=helper.top();
                Scopes.push(temp);
                helper.pop();
            }
        }
        else if(operation=="PRINT_SCOPE"){
            while(Scopes.top().is_scope_marker!=1){
                Token temp=Scopes.top();
                cout<<temp.name<<":"<<temp.value<<endl;
                Scopes.pop();
                helper.push(temp);
            }
            while(!helper.empty()){
                Token temp;
                temp=helper.top();
                Scopes.push(temp);
                helper.pop();
            }
        }
        else if(operation=="GET_DEPTH"){
            cout<<depth<<endl;
        }
    }
    return 0;
}
