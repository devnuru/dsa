#include<stdio.h>

int main() {
   int arr[] = {10, 20, 30, 40, 50, 60};
   int n = 6;
   int target = 20;
   
   int low = 0;
   int high = n - 1;
   int foundIndex = -1;

   while(low <= high ) {
      int mid = (low + high) / 2;
      
      if(arr[mid] == target){
       foundIndex = mid;
       break;
      } else if(arr[mid] < target) {
        low = mid + 1; 
      } else {
        high = mid - 1;
      }


   

   }

   printf("Target %d found at index %d \n", target, foundIndex );




    return 0;
}