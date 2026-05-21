#include <stdio.h>
#include <math.h>
#include <limits.h>

double f(double x, int siki[]);
double divide10(double a, double b, double fa, double fb, int siki[]);

int main(void) 
{
    int siki1[4] = {12, -52, 35, 0};
    // int siki2[4] = { 9, -24, 16, 0};
    int siki2[4] = {-30, 31, -10, 1};
    double a, b, fa, fb, i, flg;

    printf("式(1)解：");
    flg = 0; 
    for (i = -10; i <= 10; i++) {
        a = i;            b = i + 1;
        fa = f(a, siki1); fb = f(b, siki1);
        if (fa * fb < 0) {
            printf("%.3f ", divide10(a, b, fa, fb, siki1));
            flg = 1;
        }
    }
    if (!flg) {
        printf("%.3f ", divide10(-10, 10, f(-10, siki1), f(10, siki1), siki1));
    }
    putchar('\n');
    
    printf("式(2)解："); 
    flg = 0;
    for (i = -5; i <= 5; i++) {
        a = i;            b = i + 1;
        fa = f(a, siki2); fb = f(b, siki2);
        if (fa * fb < 0) {
            printf("%.3f ", divide10(a, b, fa, fb, siki2));
            flg = 1;
        }
    }
    if (!flg) {
        printf("%.3f ", divide10(-10, 10, f(-10, siki2), f(10, siki2), siki2));
    }
    putchar('\n');

    return 0;
}

double f(double x, int siki[]) {
    return x*x*x*siki[3] + x*x*siki[2] + x*siki[1] + siki[0];
}

double divide10(double a, double b, double fa, double fb, int siki[]) 
{
    double c[11], fc[11];
    int i, c_min, c_min2;
    double fc_min = INT_MAX, fc_min2;
    do {
        for (i = 0; i < 11; i++) {
            c[i]  = a + (fabs(a - b) / 10) * i;
            fc[i] = f(c[i], siki);
        }
        for (i = 0; i < 10; i++) {
            if (fc[i] * fc[i + 1] <= 0) {        
                a = c[i];
                b = c[i + 1];
                break;
            } else {
                if (fc[i] < fc_min) {
                    fc_min2 = fc_min;
                    fc_min = fc[i];  
                    c_min2 = c_min;
                    c_min = i;
                } 
                else if (fc[i] < fc_min2) {
                    fc_min2 = fc[i];
                    c_min2 = i;
                }
            }
        }
        if (i >= 10) {
            if (c[c_min] < c[c_min2]) {
                a = c[c_min]; 
                b = c[c_min2];
            } else {
                b = c[c_min];
                a = c[c_min2];
            }
        }
    } while (b - a >= 0.001);
    return (a + b) / 2;
}