#include<stdio.h>
#include<math.h>
# pragma comment (lib, "user32.lib")
# pragma comment (lib, "gdi32.lib")
# include <windows.h>
# include "screen_int.f"
# include "pset.f"

double fz(double x, double y) 
{
  return pow(x,3) - 3*x*pow(y,2) - 1;
}

double gz(double x, double y) 
{
  return 3*pow(x,2)*y - pow(y,3);
}
/*
void line_J(double x, double y, double J[2][2]) 
{
  J[0][0] = 3*pow(maex,2) - 3*pow(maey,2);
  J[0][1] = 6*maex*maey;
  J[1][0] = -6*maex*maey;
  J[1][1] = 3*pow(maex,2) - 3*pow(maey,2);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      J[i][j] /= 9*pow(maex*maex+maey*maey,2);
    }
  }
}*/

int main(void) 
{
  int  n, N;
  double xmin, xmax, ymin, ymax;
  double dx, dy;
  double maex, maey;
  double atox, atoy;
  double e = 0.01;
  double J[2][2];
  int i,j;

  printf("xmin=");
  scanf("%lf", &xmin);
  printf("xmax=");
  scanf("%lf", &xmax);
  printf("ymin=");
  scanf("%lf", &ymin);
  printf("ymax=");
  scanf("%lf", &ymax);

  printf("n=");
  scanf("%d", &n);

  dx = (xmax - xmin) / n;
  dy = (ymax - ymin) / n;

  screen_int(n+40, n+40, RGB(255, 255, 255));

  for(int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      maex = xmin + i * dx;
      maey = ymin + j * dy;
      N = 1000;
      while (N--) {
        J[0][0] = 3*pow(maex,2) - 3*pow(maey,2);
        J[0][1] = 6*maex*maey;
        J[1][0] = -6*maex*maey;
        J[1][1] = 3*pow(maex,2) - 3*pow(maey,2);
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 2; j++) {
                J[i][j] /= 9*pow(maex*maex+maey*maey,2);
            }
        }

        atox = maex -(J[0][0]*fz(maex,maey) + J[0][1]*gz(maex,maey));
        atoy = maey -(J[1][0]*fz(maex,maey) + J[1][1]*gz(maex,maey)); 

        if (fabs(atox - 1) + fabs(atoy - 0) < e) {
          pset(i, n-j, RGB(255, 0, 0)); 
          break;
        } else if (fabs(atox - (-0.5)) + fabs(atoy - (-sqrt(3)/2)) < e) {
          pset(i, n-j, RGB(0, 255, 0)); 
          break;
        } else if (fabs(atox - (-0.5)) + fabs(atoy - sqrt(3)/2) < e) {
          pset(i, n-j, RGB(0, 0, 255)); 
          break;
        } else {
          maex = atox;
          maey = atoy;
        }
      }
    }
  }
  return 0;
}