#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#include <windows.h>
#include "screen_int.f"
#include "pset.f"

#define _USE_MATH_DEFINES
#include <stdio.h>
#include <math.h>

typedef struct {
	double r;
	double i;
} Complex;

double r;

double f(double x, double y) 
{
	return pow(x*x + y*y, r/2) * cos(r * atan2(y, x)) - 1;
}

double g(double x, double y) 
{
	return pow(x*x + y*y, r/2) * sin(r * atan2(y, x));
}

void line_J(double x, double y, double J[2][2]) 
{
	double a = pow(x*x + y*y, r/2 - 1);
	double b = pow(x*x + y*y, r/2);
	double c = atan2(y, x);
	J[0][0] = a * (r * x * cos(r * c) - y * sin(r * c));
	J[0][1] = a * (r * y * cos(r * c) + x * sin(r * c));
	J[1][0] = a * (r * x * sin(r * c) + y * cos(r * c));
	J[1][1] = a * (r * y * sin(r * c) - x * cos(r * c));

	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < 2; j++) {
			J[i][j] /= b*b;
		}
	}
}

int main(void) 
{
	int  n, N;
	double x_min, x_max, y_min, y_max, dx, dy;
	double old_x, old_y, new_x, new_y, h1, h2, e = 0.01;
	double J[2][2];

	printf("r = "); scanf("%lf", &r);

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
		exit(1);
	}

	dx = (x_max - x_min) / n;
	dy = (y_max - y_min) / n;

	screen_int(n+40, n+40, RGB(255, 255, 255));

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			old_x = x_min + i * dx;
			old_y = y_min + j * dy;
			N = 1000;
			while (N--) {
				line_J(old_x,old_y,J);

				h1 = -(J[0][0]*f(old_x,old_y) + J[0][1]*g(old_x,old_y));
				h2 = -(J[1][0]*f(old_x,old_y) + J[1][1]*g(old_x,old_y));

				new_x = old_x + h1;  new_y = old_y + h2; 
				
				if (fabs(new_x*new_x + new_y*new_y - 1) < e && fabs(atan2(new_y,new_x)) < e) {
					pset(i, n-j, RGB(255, 0, 0)); 
					break;
 				} else if (fabs(new_x*new_x + new_y*new_y - 1) < e && fabs(atan2(new_y,new_x)-M_PI*2/r) < e) {
					pset(i, n-j, RGB(0, 255, 0)); 
					break;
				}	else if (fabs(new_x*new_x + new_y*new_y - 1) < e && fabs(atan2(new_y,new_x)+M_PI*2/r) < e) {
					pset(i, n-j, RGB(0, 0, 255)); 
					break;
				}	else {
					old_x = new_x;
					old_y = new_y;
				}
			}
		}
	}
	printf("\n\x1b[32mやりますねぇ！\n");
	printf("\x1b[0m");
	return 0;
}
