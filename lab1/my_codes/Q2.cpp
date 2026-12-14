#include <iostream>
using namespace std;

int main() {
  //taking input
  int m,n,k;
  cin>>m>>n>>k;
  int** mat=new int*[m];
  for(int i=0; i<m; i++){
    mat[i]=new int[n];
    for(int j=0; j<n; j++){
      cin>> mat[i][j];
    }
  }

  // checking if it is divisible
  if(m%k!=0 || n%k!=0){
    cout<<-1;
  }

  //continuing otherwise
  else{
    int** new_mat=new int*[m/k];
    for(int i=0; i<m/k; i++){
      new_mat[i]=new int[n/k];
      for(int j=0; j<n/k; j++){
	      new_mat[i][j]=0;
	      for(int a=0; a<k; a++){
	        for(int b=0; b<k; b++){
	          new_mat[i][j]+=mat[k*i+a][k*j+b];
	        }
	      }
	      new_mat[i][j]/=(k*k);
      }
    }
    for(int i=0; i<m/k; i++){
      for(int j=0; j<n/k; j++){
	      cout<<new_mat[i][j]<<' ';
      }
      cout<<endl;
    }
    for(int i=0; i<m/k; i++){
      delete[] new_mat[i];
    }
    delete[] new_mat;
  }

  for(int i=0; i<m; i++){
    delete[] mat[i];
  }
  delete[] mat;
    // Code here
    return 0;
}
