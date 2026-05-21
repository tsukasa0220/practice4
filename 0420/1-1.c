#include <stdio.h> 
#define N 3 
int main(){ 
    double x[] = {2.0000, 3.0000, 4.0000};
    double y[] = {-2.0000, 3.0000, -4.0000};
    double z = 0.0;

    printf("x:");
    for (int i = 0; i < N; i++) {
        printf("%10.4f", x[i]);
    }
    putchar('\n');
    printf("y:");
    for (int i = 0; i < N; i++) {
        printf("%10.4f", y[i]);
    }
    putchar('\n');
    printf("z=");
    for (int i = 0; i < N; i++) {
        z += x[i] * y[i];
    }
    printf("%10.4f\n", z);
}
