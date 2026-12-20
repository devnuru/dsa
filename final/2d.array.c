#include <stdio.h>

int main() {
    int arr[2][3] = {
        {10, 20, 30}, // row 0;
        {40, 50, 60} // row 1
    };

    int max = arr[0][0];

    for (int row = 0; row < 2; row++) {
        int rowSum = 0;
        int colSum = 0;
      for(int col = 0; col < 3; col++) {
        printf("%d ", arr[row][col]);
        rowSum = rowSum + arr[row][col];
        if(arr[row][col] > max) {
            max = arr[row][col];
        }
        
      }

      printf("\n"); // go to the next line after finishing one row
      printf("Row %d sum = %d\n", row, rowSum);
    //   printf("Column %d sum = %d \n", col, colSum);
    };

    printf("Max value = %d\n", max);


      
       for(int col = 0; col < 3; col++){
       int colSum = 0;
     for (int row = 0; row < 2; row++) {
        colSum = colSum + arr[row][col];
      }

      printf("\n"); // go to the next line after finishing one row
      printf("Col %d sum = %d\n", col, colSum);
    //   printf("Column %d sum = %d \n", col, colSum);
    }

    return 0;
}