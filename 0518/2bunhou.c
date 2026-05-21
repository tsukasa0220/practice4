#include <stdio.h>

double f(double x, int siki[]) {
    return x*x*x*siki[3] + x*x*siki[2] + x*siki[1] + siki[0];
}

double divide2(double a, double b, double fa, double fb, int siki[]) 
{
    double c, fc;
    do {
        c = (a + b) / 2;
        fc = f(c, siki);
        if (fc == 0) {
            return c;
        } else if (fc * fa > 0) {
            a = c;
        } else {      // fc*fb < 0
            b = c;
        }
    } while (b - a >= 0.01);
    return (a + b) / 2;
}

int main(void) 
{
    int siki1[4] = { -7,  -2, -2, 5};
    int siki2[4] = {-15, -22, 48, 0};
    //int siki2[4] = {-30, 31, -10, 1};
    double a, b, fa, fb;

    printf("式(1)解：");
    for (int i = -10; i <= 10; i++) {
        a = i;            b = i + 1;
        fa = f(a, siki1); fb = f(b, siki1);
        if (fa * fb < 0) {
            printf("%.3f ", divide2(a, b, fa, fb, siki1));
        }
    }
    putchar('\n');

    printf("式(2)解：");
    for (int i = -10; i <= 10; i++) {
        a = i;            b = i + 1;
        fa = f(a, siki2); fb = f(b, siki2);
        if (fa * fb < 0) {
            printf("%.3f ", divide2(a, b, fa, fb, siki2));
        }
    }
    putchar('\n');
    return 0;
}