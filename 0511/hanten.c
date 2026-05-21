#include <stdio.h>
#include <math.h>
#define LEN 3

void jacobi(double a[LEN][LEN], double b[LEN], double x[LEN]);
void gauss_seidel(double a[LEN][LEN], double b[LEN], double x[LEN]);

int main(void) 
{
    double a[LEN][LEN] = {{5, 2, 1}, {1, 4, 2}, {2, 1, 4}};
    double b[LEN] = {17, 16, 11};
    double x[LEN] = {0, 0, 0};

    jacobi(a, b, x);

    gauss_seidel(a, b, x);

    return 0; 
}

void jacobi(double a[LEN][LEN], double b[LEN], double x[LEN]) {
    int i, j, k = 0;
    double e;
    double r[LEN], x_new[LEN];

    for (i = 0; i < LEN; i++) {
        x[i] = 0.0;
    }

    printf("ヤコビ法\n");
    printf(" k |  x(1)  |  x(2)  |  x(3)  |   e   \n");
    printf("--------------------------------------\n");
    printf(" 0 |      0 |      0 |      0 |      6\n");

    do {
        for (i = 0; i < LEN; i++) {
            r[i] = b[i];
            for (j = 0; j < LEN; j++) {
                if (i != j) {
                    r[i] -= a[i][j] * x[j];
                    //printf("%f\n", x[j]);
                }
            }
            x_new[i] = r[i] / a[i][i];
        }
    
        for (i = 0; i < LEN; i++) {
            x[i] = x_new[i];
        }

        e = fabs(x[0] -2) + fabs(x[1] -3) + fabs(x[2] -1);

        printf("%2d | ", k + 1);
        for (i = 0; i < LEN; i++) {
            printf("%.4f | ", x[i]);
        }
        printf("%.4f\n", e);

        if (e < 0.001) {break;}
    } while (++k);
    putchar('\n');
}

void gauss_seidel(double a[LEN][LEN], double b[LEN], double x[LEN]) {
    int i, j, k = 0;
    double e;
    double r[LEN], x_new[LEN];

    for (int i = 0; i < LEN; i++) {
        x[i] = 0.0;
    }

    printf("ガウス・ザイデル法\n");
    printf(" k |  x(1)  |  x(2)  |  x(3)  |   e   \n");
    printf("--------------------------------------\n");
    printf(" 0 |      0 |      0 |      0 |      6\n");

    do {
        for (i = 0; i < LEN; i++) {
            r[i] = b[i];
            for (j = 0; j < LEN; j++) {
                if (i != j) {
                    r[i] -= a[i][j] * x[j];
                }
                
            }
            x[i] = r[i] / a[i][i];

        }
        e = fabs(x[0] -2) + fabs(x[1] -3) + fabs(x[2] -1);

        printf("%2d | ", k + 1);
        for (i = 0; i < LEN; i++) {
            printf("%.4f | ", x[i]);
        }
        printf("%.4f\n", e);

        if (e < 0.001) {break;}
    } while (++k);
}