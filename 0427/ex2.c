#include <stdio.h>
#define N 3

static void display(double a[][N]);

int main()
{
  double a[N][N] = {{2.0, 5.0, -3.0},
                    {4.0, 5.0, -3.0},
                    {-1.0, -5.0, 4.0}};

  display(a);

  int i = 1;
  int j = 2;
  double t = 2;
  for(int k = 0; k < N; k++){
    a[i][k] += a[j][k] * t;
  } 

  display(a);

}

void display(double a[][N])
{  
  printf("------------ Matrix ------------\n");
  for(int i = 0; i < N; i++){
    for(int j = 0; j < N; j++){
      printf("%10.4f", a[i][j]);
    }
    putchar('\n');
  }
  printf("--------------------------------\n\n");
}