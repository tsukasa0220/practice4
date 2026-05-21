#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#include <windows.h>
#include "screen_int.f"
#include "pset.f"
#include <stdio.h>
#include <math.h>

int main() 
{
    double x, a, a_min = 0, a_max = 2;
    int n;

    printf("n = "); scanf("%d", &n);
    if (n < 0) {
        exit(1);
    }

    double da = (a_max-a_min) / n;

    screen_int(n + 40, n + 40, RGB(255, 255, 255));
    for (int i = 0; i <= n; i++) {
        x = 0.1;
        a = a_min + i * da;
        for (int j = 1; j <= 1000; j++) {
            x = pow(x,2) - a;
            if (j >= 980) {
                pset(i, (int)(n/2 - x * n/5.0), RGB(0, 0, 0));
            }
        }
    }
}