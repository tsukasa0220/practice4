#include <stdio.h>
#include <math.h>

double newton(double x);

int main(void) 
{
    double x = 3;
    printf("%.5f\n", newton(x));
    return 0;
}

double newton(double x) 
{
    double new_x;
    while (1) {
        new_x = (x*x + 2) / (2*x);
        if (fabs(x - new_x) < 0.00001) {
            return new_x;
        } else {
            x = new_x;
        }
    }
}