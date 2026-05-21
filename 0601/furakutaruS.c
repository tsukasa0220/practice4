#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#include <windows.h>
#include "screen_int.f"
#include "pset.f"

#define _USE_MATH_DEFINES
#include <stdio.h>
#include <math.h>

typedef struct {
	double re;
	double im;
} Complex;

int main(void) 
{
	int  n, N, r, i, j, k;
	double x_min, x_max, y_min, y_max, dx, dy, a, b, c, d, alpha;
	double old_x, old_y, new_x, new_y, h1, h2, e = 0.01, θ;

	Complex p[100];

	puts("rの値を入力してください");
	printf("r = "); scanf("%d", &r);

	θ = 2 * M_PI / r;

	for (int i = 0; i < r; i++) {
		p[i].re = cos(θ * i);
		p[i].im = sin(θ * i);
		printf("r=%.2f i=%.2f\n", p[i].re, p[i].im);
	}

	puts("複素数平面上の範囲を指定してください");
	printf("x_min = "); scanf("%lf", &x_min);
	printf("x_max = "); scanf("%lf", &x_max);
	printf("y_min = "); scanf("%lf", &y_min);
	printf("y_max = "); scanf("%lf", &y_max);
	if (x_min >= x_max || y_min >= y_max) {
		puts("最小値と最大値が不正な値です");
		exit(1);
	}

	puts("画像の大きさ(n × n)を指定してください");
	printf("n = "); scanf("%d", &n);
	if (n <= 0 || n > fabs(x_min)+fabs(x_max) || n > fabs(y_min)+fabs(y_max)) {
		puts("画像の大きさが不正な値です");
		//exit(1);
	}

	dx = (x_max - x_min) / n;
	dy = (y_max - y_min) / n;

	screen_int(n+40, n+40, RGB(255, 255, 255));

	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			old_x = x_min + i * dx;
			old_y = y_min + j * dy;
			N = 1000;
			while (N--) {
				alpha = sqrt(pow(old_x, 2) + pow(old_y, 2));
				θ = atan2(old_y, old_x);

				a = r * pow(alpha, r-1) * cos((r-1)*θ);
				b = r * pow(alpha, r-1) * sin((r-1)*θ);
				c = pow(alpha, r) * cos(r*θ) -1;
				d = pow(alpha, r) * sin(r*θ);
				
				h1 = (a*c + b*d) / (pow(a, 2) + pow(b, 2));
				h2 = (a*d - b*c) / (pow(a, 2) + pow(b, 2));

				new_x = old_x - h1;  new_y = old_y - h2; 

				for (k = 0; k < r; k++) {
					if (fabs(new_x - p[k].re) < e && fabs(new_y - p[k].im) < e) {
						pset(i, n-j, RGB(120*k, 50*k, 20*k));
						break;
					}
				}
				if (k < r) {
					break;
				}
				old_x = new_x;
				old_y = new_y;
			}	
		}
	}
	printf("\n\x1b[32mやりますねぇ！\n");
	printf("\x1b[0m");
	return 0;
}