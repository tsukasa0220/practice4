# pragma comment ( lib , " user32 . lib ")
# pragma comment ( lib , " gdi32 . lib ")
# include "Windows.h"
# include "screen_int.f"
# include "pset.f"

#include <stdio.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 100

typedef struct {
    double real;
    double imag;
} Complex;

Complex complex_add(Complex a, Complex b) {
    Complex result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

Complex complexmlti(Complex a, Complex b) {
    Complex result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

int mandelbrot(Complex c) {
    Complex z = {0.0, 0.0};
    int iter;
    for (iter = 0; iter < MAX_ITER; iter++) {
        z = complex_add(complexmlti(z, z), c);
        if (z.real * z.real + z.imag * z.imag > 4.0)
            break;
    }
    return iter;
}

int main() {
    double center_real = 0.0; // 中心座標の実部
    double center_imag = 0.0; // 中心座標の虚部
    double width = 4.0; // 幅

    int x, y;
    screen_int ( n +40 , n +40 , RGB (255 ,255 ,255))
    pset (i , j , RGB (255 ,0 ,0))
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            // 実部と虚部をマッピングする
            double real = center_real + (x - WIDTH / 2.0) * width / WIDTH;
            double imag = center_imag + (y - HEIGHT / 2.0) * width / HEIGHT;

            Complex c = {real, imag};
            int value = mandelbrot(c);

            // 色の割り当て
            int red = value % 256;
            int green = (value * 2) % 256;
            int blue = (value * 3) % 256;

            // カラーコードの出力
            printf("\x1b[48;2;%d;%d;%dm  ", red, green, blue);
        }
        printf("\x1b[0m\n"); // リセット
    }

    return 0;
}