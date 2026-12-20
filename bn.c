#include<stdio.h>

int main()

{
    int arr [7] = {6,5,4,3,2,1,1};
    int left = 0;
    int right = 6;
    int search_value = 4;

    while (left <= right)
    {
        int middle = (left + right)/2;
        if (search_value == arr [ middle])
        {
            printf("%d", middle);
            break;
        }
        else if (search_value > arr [ middle] )
            right = middle -1;
        else if ( search_value < arr [ middle ] )
            left  = middle + 1;
    }
    if (left > right )
        printf("Not Found");
}