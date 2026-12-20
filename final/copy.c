#include <stdio.h> 

int main() {
    int n;

    printf("ENTER NUMBER OF ELEMENTS: ");
    scanf("%d", &n);

    int source[n], destination[n];

    printf("Enter %d elements: \n", n);
    for(int i = 0; i < n; i++) {
     scanf("%d", &source[i]);
    }
    for(int i = 0; i < n; i++) {
      destination[i] = source[i];
    }

    printf("source array:");
    for(int i =0; i < n; i++){
        printf("%d", source[i]);

    }
    printf("\nDestination array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", destination[i]);
    }
    printf("\n");




    return 0;
}