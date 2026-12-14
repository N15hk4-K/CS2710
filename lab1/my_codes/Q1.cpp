#include <iostream>
using namespace std;

int main() {
  // taking the filter matrix as input
  int k;
  cin>>k;
  int** filter=new int*[k];
  for(int i=0; i<k; i++){
    filter[i]=new int[k];
    for(int j=0; j<k; j++){
      cin>>filter[i][j];
    }
  }

  // taking the image matrix as input
  int m;
  int n;
  cin>>m>>n;
  int** mat=new int*[m];
  for(int i=0; i<m; i++){
    mat[i]=new int[n];
    for(int j=0; j<n; j++){
      cin>>mat[i][j];
    }
  }

  // creating new matrix
  int** new_mat=new int*[m-k+1];
  for(int i=0; i<(m-k+1); i++){
    new_mat[i]=new int[n-k+1];
    for(int j=0; j<(n-k+1); j++){
      new_mat[i][j]=0;
      for(int a=0; a<k; a++){
	      for(int b=0; b<k; b++){
	        new_mat[i][j]+= (mat[i+a][j+b]*filter[a][b]);
	      }
      }
    }
  }

  // printing out the matrix
  for(int i=0; i<m-k+1; i++){
    for(int j=0; j<n-k+1; j++){
      cout<<new_mat[i][j]<<' ';
    }
    cout<<endl;
  }

  //freeing all memory
  for(int i=0; i<k; i++){
    delete[] filter[i];
  }
  delete[] filter;
  for(int i=0; i<m; i++){
    delete[] mat[i];
  }
  delete[] mat;
  for(int i=0; i<(m-k+1); i++){
    delete[] new_mat[i];
  }
  delete[] new_mat;
    // Code here
    return 0;
}
