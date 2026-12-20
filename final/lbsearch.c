#include <stdio.h>

// Linear search works on any array(sorted or unsorted)
// Binar search requires a sorted array(ascending or descending)


int main() {
    int arr[] = {25, 30, 10, 450, 50, 15};
    int n = 6;
    int target = 40;
    int foundIndex = -1;

    for(int i = 0; i < n; i++) {
        if(arr[i] == target) {
         foundIndex = i;
         break;
        }
    }

    if(foundIndex != -1) {
        printf("Found %d at index %d \n", target, foundIndex);
    } else {
        printf("%d not found \n", target);
    }


    // Binary Search 
    
    int biArr[] = {10, 20, 30, 40, 50, 60};
    int num = 6;
    int bitarget = 40;

    int low = 0;
    int high = num - 1;
    int bifoundIndex = -1;

    while(low <= high) {
      int mid = low + (high - low) / 2;
       // int mid = (low + high) / 2;  
       if(biArr[mid] == bitarget ) {
        bifoundIndex = mid; 
        break;

       } else if (biArr[mid] < bitarget) {
        low = mid + 1;

       } else{
        high = mid - 1;
       } 
    }

    if (bifoundIndex != -1) {
        printf("Using Binary Search Found %d at index %d \n", bitarget, bifoundIndex);
    } else{
        printf("%d not found", bitarget);
    }



    return 0;


}