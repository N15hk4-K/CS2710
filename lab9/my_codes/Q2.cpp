#include <iostream>
#include <queue>
#include <string>
using namespace std;

struct Order{
    int id;
    int price;
    int quantity;     // remaining quantity
    int arrival_time;

    Order(int id,int p,int q,int time){
        this->id=id;
        this->price=p;
        this->quantity=q;
        this->arrival_time=time;
    }
};

class GreaterOrder {
    public:
    bool operator()(const Order* a, const Order* b) const{
        if(a->price!=b->price){
            return a->price < b->price;
        }
        return a->arrival_time > b->arrival_time;
    }
};

class LowerOrder {
    public:
    bool operator()(const Order* a, const Order* b) const{
        if(a->price!=b->price){
            return a->price > b->price;
        }
        return a->arrival_time > b->arrival_time;
    }
};

class OrderBook{
private:
    /*
    Define your variables and methods here 
    */
    priority_queue<Order*,vector<Order*>, GreaterOrder> bids;
    priority_queue<Order*,vector<Order*>, LowerOrder> asks;
    int time=0;

    // Prints "TRADE buy_id sell_id price quantity". The buy order's id always comes first,
    // and the price is the resting order's price.
    void printTrade(int buy_id, int sell_id, int price, int quantity){
        cout<<"TRADE "<<buy_id<<" "<<sell_id<<" "<<price<<" "<<quantity<<endl;
    }

public:
    /*
    Define your variables and methods here 
    */
   
    // Matches an incoming buy order against the asks, then rests any remainder as a bid.
    void processBuy(int id, int price, int quantity){
        //cout<<"just started"<<endl;
        while(!asks.empty() && price>=asks.top()->price && quantity!=0){
            Order* top_ask=asks.top();
            int t=min(quantity, top_ask->quantity);
            printTrade(id, top_ask->id, top_ask->price, t);
            quantity-=t;
            top_ask->quantity-=t;
            if(top_ask->quantity==0){
                asks.pop();
            }
        }
        //cout<<"while loop over"<<endl;
        if(quantity>0){
            time++;
            Order* new_bid=new Order(id,price,quantity,time);
            bids.push(new_bid);
        }
        //cout<<"done"<<endl;
    }

    // Matches an incoming sell order against the bids, then rests any remainder as an ask.
    void processSell(int id, int price, int quantity){
        while(!bids.empty() && price<=bids.top()->price && quantity!=0){
            Order* top_bid=bids.top();
            int t=min(quantity, top_bid->quantity);
            printTrade(top_bid->id, id, top_bid->price, t);
            quantity-=t;
            top_bid->quantity-=t;
            if(top_bid->quantity!=0){
                bids.pop();
            }
        }
        if(quantity>0){
            time++;
            Order* new_ask=new Order(id,price,quantity,time);
            asks.push(new_ask);
        }
    }

    // Prints "BEST BID p q | BEST ASK p q", with "-" for an empty side.
    void printBestOrders(){
        cout<<"BEST BID ";
        if(!bids.empty()){
            Order* top_bid=bids.top();
            cout<<top_bid->price<<" "<<top_bid->quantity;
        }else{
            cout<<"-";
        }
        cout<<" | BEST ASK ";
        if(!asks.empty()){
            Order* top_ask=asks.top();
            cout<<top_ask->price<<" "<<top_ask->quantity<<endl;
        }else{
            cout<<"-"<<endl;
        }
    }
};

int main() {
    /*
    Fill the driver code here
    */
    int N;
    cin>>N;
    string command;
    OrderBook mybook;
    while(N--){
        cin>> command;
        if(command=="SELL"){
            int id, price, quantity;
            cin>>id>>price>>quantity;
            //cout<<"hi";
            mybook.processSell(id,price,quantity);
        }
        else if(command=="BUY"){
            int id, price, quantity;
            cin>>id>>price>>quantity;
            mybook.processBuy(id,price,quantity);
        }
        else if(command=="PRINT"){
            mybook.printBestOrders();
        }
    }
}

