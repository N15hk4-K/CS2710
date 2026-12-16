#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <math.h>
#include <iomanip>
using namespace std;

class HashTable {
    private:
    vector<string> double_hash;
    double double_cost;
    vector<set<string>> chain_hash;
    double chain_cost;
    int mod;
    int queries;

    int prim_hash(string s){
        int h=0;
        for(int i=0; i<s.length(); i++){
            h=(31*h + unsigned(s[i]))%mod;
        }
        return h;
    }

    int sec_hash(string s){
        int g=0;
        for(int i=0; i<s.length(); i++){
            g=(37*g + unsigned(s[i]))%(mod-1);
        }
        return g;
    }

    void insert_in_chain(string s){
        int h=prim_hash(s);
        int l=s.length();
        double e=1+ceil(log2(chain_hash[h].size()+1));
        chain_cost+=(l+e);
        if(chain_hash[h].find(s)!=chain_hash[h].end()){
            cout<<"EXISTS";
            return;
        }
        auto result = chain_hash[h].insert(s);
        if(result.second==true) cout<<"INSERTED";
        else cout<<"FAILED";
    }

    void insert_in_double(string s){
        int H=prim_hash(s);
        int l=2*(s.length());
        int e=0;
        int d=sec_hash(s)+1;
        int store=-1;
        int h=0;
        for(int i=0; i<mod; i++){
            h=(H+i*d)%mod;
            e++;
            if(double_hash[h]=="EMPTY"){
                if(store!=-1){
                    double_hash[store]=s;
                }else{
                    double_hash[h]=s;
                }
                cout<<"INSERTED";
                double_cost+=(l+e);
                return;
            }
            else if(double_hash[h]=="DELETED"){
                if(store==-1) store=h;
            }
            else if(double_hash[h]==s){
                cout<<"EXISTS";
                double_cost+=(l+e);
                return;
            }
        }
        if(store==-1) cout<<"FAILED";
        else {
            double_hash[store]=s;
            cout<<"INSERTED";
        }
        double_cost+=(l+e);
    }

    void is_in_chain(string s){
        int l=s.length();
        int h=prim_hash(s);
        double e=1+ceil(log2(chain_hash[h].size()+1));
        chain_cost+=(l+e);
        if(chain_hash[h].find(s)!=chain_hash[h].end()){
            cout<<"YES";
            return;
        }
        cout<<"NO";
    }

    void is_in_double(string s) {
        int H=prim_hash(s);
        int l=2*(s.length());
        int d=sec_hash(s)+1;
        int e=0;
        int h=0;
        for(int i=0; i<mod; i++){
            h=(H+i*d)%mod;
            e++;
            if(double_hash[h]=="EMPTY"){
                cout<<"NO";
                double_cost+=(l+e);
                return;
            }
            else if(double_hash[h]=="DELETED"){
                continue;
            }
            else if(double_hash[h]==s){
                cout<<"YES";
                double_cost+=(l+e);
                return;
            }
        }
        cout<<"NO";
        double_cost+=(l+e);
    }

    void del_chain(string s) {
        int h=prim_hash(s);
        int l=s.length();
        double e=1+ceil(log2(chain_hash[h].size()+1));
        chain_cost+=(l+e);
        if(chain_hash[h].find(s)!=chain_hash[h].end()){
            size_t removed = chain_hash[h].erase(s);
            if (removed==1) cout<<"REMOVED";
            else cout<<"FAILED";
            return;
        }
        cout<<"NOT_FOUND";
    }

    void del_double(string s) {
        int H=prim_hash(s);
        int d=sec_hash(s)+1;
        int l= 2*(s.length());
        int e=0;
        int h=0;
        for(int i=0; i<mod; i++){
            h=(H+i*d)%mod;
            e++;
            if(double_hash[h]=="EMPTY"){
                cout<<"NOT_FOUND";
                double_cost+=(l+e);
                return;
            }
            else if(double_hash[h]=="DELETED"){
                continue;
            }
            else if(double_hash[h]==s){
                double_hash[h]="DELETED";
                cout<<"REMOVED";
                double_cost+=(l+e);
                return;
            }
        }
        cout<<"NOT_FOUND";
        double_cost+=(l+e);
    }

    public:
    HashTable(int m){
        mod=m;
        double_cost=0;
        chain_cost=0;
        queries=0;
        string s="EMPTY";
        set<string> bucket;
        for(int i=0; i<m; i++){
            double_hash.push_back(s);
            chain_hash.push_back(bucket);
        }
        //cout<<double_hash.size()<<" "<<chain_hash.size();
    }

    void insert(string s) {
        insert_in_chain(s);
        cout<<" ";
        insert_in_double(s);
        cout<<endl;
        queries++;
    }

    void contains(string s) {
        is_in_chain(s);
        cout<<" ";
        is_in_double(s);
        cout<<endl;
        queries++;
    }

    void remove(string s){
        del_chain(s);
        cout<<" ";
        del_double(s);
        cout<<endl;
        queries++;
    }

    void print(string s){
        if(s=="CHAIN"){
            for (int i = 0; i < mod; ++i) {
                cout << i << ": ";
                if (chain_hash[i].empty()) {
                cout << "EMPTY";
                } else {
                    for (const string& s : chain_hash[i]) {
                        cout << s << " ";
                    }
                }
                cout << "\n";
            }
        }
        else if(s=="DOUBLE"){
            for (int i = 0; i < mod; ++i) {
                cout << i << ": "<<double_hash[i]<<endl;
            }
        }
    }

    void stats() {
        if (queries==0) {
            cout<<"NA NA"<<endl;
            return;
        }
        double chain_avg=chain_cost/queries;
        double double_avg=double_cost/queries;
        cout<<fixed << setprecision(2) << chain_avg <<" "<< fixed << setprecision(2)<< double_avg<<endl;
    }
};

int main() {
    int m, q;
    cin>>m>>q;
    HashTable my_hash(m);
    string command;
    while(q--){
        cin>>command;
        if(command=="REGISTER"){ //done
            string s;
            cin>>s;
            cout<<s<<endl;
            my_hash.insert(s);
        }
        else if(command=="CHECK"){
            string s;
            cin>>s;
            cout<<s<<endl;
            my_hash.contains(s);
        }
        else if(command=="CANCEL") {
            string s;
            cin>>s;
            cout<<s<<endl;
            my_hash.remove(s);
        }
        else if(command=="TABLE"){ //done
            string method;
            cin>>method;
            my_hash.print(method);
        }
        else if(command=="STATS"){
            my_hash.stats();
        }
   }
}
