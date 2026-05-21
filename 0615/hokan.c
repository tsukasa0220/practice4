#include <stdio.h>

int main()
{
    double x_k[3] = {0, 1, 3},
           f_k[3] = {10, 9.05, 7.41};
    double x = 2, p;
    
    p = (x-x_k[1])*(x-x_k[2])/(x_k[0]-x_k[1])/(x_k[0]-x_k[2]) * f_k[0] + 
        (x-x_k[0])*(x-x_k[2])/(x_k[1]-x_k[0])/(x_k[1]-x_k[2]) * f_k[1] + 
        (x-x_k[0])*(x-x_k[1])/(x_k[2]-x_k[0])/(x_k[2]-x_k[1]) * f_k[2];

    printf("p = %.2f\n", p); 

    return 0;
}