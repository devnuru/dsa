#include <stdio.h>
#define CAP 20

void printArr(int arr[], int n) {
    
    for(int i = 0; i < n; i++){
      printf("%d", arr[i]);
     
    }
     printf(" \n");

}


int insertAt(int arr[], int *n, int index, int value) {
   
    if(*n >= CAP || index < 0  || index > *n ) {
        return 0;
    }
    for(int i = *n; i > index; i--){
        arr[i] = arr[i - 1];

    }
    arr[index] = value;
    (*n)++;
    return 1;

}



int main (){
    int arr[CAP] = {10, 20, 30, 40, 50};
    int n = 5;
    printf("Original: ");
    printArr(arr, n);


    // insert 25 at index 2
    insertAt(arr, &n, 2, 25);
    printArr(arr, n);
}
