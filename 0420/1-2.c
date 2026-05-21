#include <stdio.h>
#define N 3

int main() {
    double a[][N] = {{3.0000, 2.0000, 1.0000},
                     {6.0000, 5.0000, 4.0000},
                     {9.0000, 8.0000, 7.0000}};
    double x[]   = {2.0000, -3.0000, 4.0000};
    double y[]   = {0.0, 0.0, 0.0};

    printf("A:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%10.4f", a[i][j]);
        }
        putchar('\n');
    }
    printf("x:");
    for (int i = 0; i < N; i++) {
        printf("%10.4f", x[i]);
    }
    putchar('\n');
    printf("y:");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            y[i] += a[i][j] * x[j];
        }
        printf("%10.4f", y[i]);
    }
    putchar('\n');
}