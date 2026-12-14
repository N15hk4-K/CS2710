#include <iostream>
using namespace std;

int main() {
    // Code here
    int N;
    cin>>N;
    int original[N];
    for(int i=0; i<N; i++){
        cin>>original[i];
    }

    //standard gap sequence
    int copy[N];
    for(int i=0; i<N; i++){
        copy[i]=original[i];
    }
    cout<<"Standard Gap Sequence:\n";
    int total_shifts=0;
    for(int gap=N/2; gap>0; gap/=2){
        int i;
        int j;
        int temp;
        int shifts=0;
        for(i=0; i<N; i++){
            temp=copy[i];
            j=i-gap;
            while(j>=0 && copy[j]>temp){
                copy[j+gap]=copy[j];
                shifts++;
                j-=gap;
            }
            copy[j+gap]=temp;
        }
        cout<<"Gap "<<gap<<":";
        for(int k=0; k<N; k++){
            cout<<" "<<copy[k];
        }
        cout<<" | Shifts: "<<shifts<<endl;
        total_shifts+=shifts;
    }
    cout << "Total Shifts: " << total_shifts << "\n\n";

    //now for the custom gap sequence
    int Q;
    cin>>Q;
    for(int q=0; q<Q; q++){
        for(int i=0; i<N; i++){
            copy[i]=original[i];
        }
        int K;
        cin>>K;
        cout << "Custom Gap Sequence " << q+1 << ":\n";
        int total_shifts=0;
        for(int k=0; k<K; k++){
            int gap;
            cin>>gap;
            int i;
            int j;
            int temp;
            int shifts=0;
            for(i=0; i<N; i++){
                temp=copy[i];
                j=i-gap;
                while(j>=0 && copy[j]>temp){
                    copy[j+gap]=copy[j];
                    shifts++;
                    j-=gap;
                }
                copy[j+gap]=temp;
            }
            cout<<"Gap "<<gap<<":";
            for(int m=0; m<N; m++){
                cout<<" "<<copy[m];
            }
            cout<<" | Shifts: "<<shifts<<endl;
            total_shifts+=shifts;
        }
        cout << "Total Shifts: " << total_shifts << "\n\n";
    }
    return 0;
}
