#include <stdio.h>

int main () {

    // Selection sort


// 1. Select the first element as minimum
// 2. compare minimum with the second element. If second element is smaller than minimum, assign the sercond element as minimum.

// compare minimum with the third element. Again, if the third element is smaller, then assign minimum to the third element otherwise do nothing. The process goes on until the last element.


// 3. After each iteration, minimum is placed in the front of the unsorted list.


// 4. For each iteration, indexing starts from the first unsorted element. Step 1 to 3 are repeated until all the elements are placed at their correct position.

int arrS[] = {7, 3, 9, 1, 4};

int size = sizeof(arrS) / sizeof(arrS[0]);

for(int start = 0; start < size - 1; start++) {
 int smallest = start;

 for(int index = start + 1; index < size; index++) {
   if(arrS[index] < arrS[smallest]) {

    smallest = index;


   }
 }

   int temp = arrS[start];

   arrS[start] = arrS[smallest];
   arrS[smallest] = temp;
   


}


for(int i = 0; i < size; i++) {
    printf("%d ", arrS[i]);
}
printf("\n");


    return 0;
}