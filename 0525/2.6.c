#include <stdio.h>
#include <math.h>

double newton(double x);

int main(void) 
{
    double x=-1;
    printf("(1) %7.4f\n", newton(x));

    x=3;
    printf("(2) %7.4f\n", newton(x));
    return 0;
}

double newton(double x) 
{
    double new_x;
    while (1) {
        new_x = (x*x + 1) / (2*x - 2);
        if (fabs(x - new_x) < 0.0001) {
            return new_x;
        } else {
            x = new_x;
        }
    }
}
double x_old, y_old

				new_x = (pow(x,5) - pow(x,2) + x*pow(y,4) + 2*pow(y,2)*pow(x,3) + pow(y,2)) / (3 * pow(pow(x,2)+pow(y,2), 2));
				new_y = (y * (pow(x,4) + 2*x + pow(y,4) + 2*pow(x*y,2))) / (3 * pow(pow(x,2)+pow(y,2), 2));