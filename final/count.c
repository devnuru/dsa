#include <stdio.h>

int main() {
    int arr[] = {10, 20, 30, 10, 40, 20, 10};
    int n = sizeof(arr) / sizeof(arr[0]);
    int duplicateCount = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i] == arr[j]) {
                duplicateCount++;
                break; // Avoid counting the same element multiple times
            }
        }
    }

    printf("Total duplicate elements = %d\n", duplicateCount); // Output: 3

    return 0;
}