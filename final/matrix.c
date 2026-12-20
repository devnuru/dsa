#include <stdio.h>

int main() {
    int rows = 2, cols = 3;

    int A[2][3] = {
        {1, 2, 3},
        {4, 5, 6}
    };

    int B[2][3] = {
        {10, 20, 30},
        {40, 50, 60}
    };

    int sum[2][3];

    // Add corresponding elements of A and B
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            sum[r][c] = A[r][c] + B[r][c];
        }
    }

    // Print the resulting matrix
    printf("Sum of the two matrices:\n");
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            printf("%d ", sum[r][c]);
        }
        printf("\n");
    }

    return 0;
}
