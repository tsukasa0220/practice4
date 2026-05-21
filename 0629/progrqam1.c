#include <stdio.h>
#include <math.h>

int main(void)
{
    double h = 0.1, x = 1, y = 1, shinchi, gosa, k1, k2, k3, k4;
    for (int j = 1; j <= 10; j++) {
        y = y + h * -y;
        x += h;
        shinchi = exp(-x+1);
        gosa = (y - shinchi) / shinchi;
        printf("j=%2d, x=%.1f, Y=%f, 真値=%f, 相対誤差=%.10f", j, x, y, shinchi ,gosa);
        puts("");
    }
    puts("");

    x = 1;
    y = 1;
    for (int j = 1; j <= 10; j++) {
        k1 = h * -y;
        k2 = h * -(y + k1);
        y = y + (k1 + k2) / 2;
        x += h;
        shinchi = exp(-x+1);
        gosa = (y - shinchi) / shinchi;
        printf("j=%2d, x=%.1f, Y=%f, 真値=%f, 相対誤差=%.10f", j, x, y, shinchi ,gosa);
        puts("");
    }
    puts("");

    x = 1;
    y = 1;
    for (int j = 1; j <= 10; j++) {
        k1 = h * -y;
        k2 = h * -(y + k1/2);
        k3 = h * -(y + k2/2);
        k4 = h * -(y + k3);
        y = y + (k1 + 2*k2 + 2*k3 + k4) / 6;
        x += h;
        shinchi = exp(-x+1);
        gosa = (y - shinchi) / shinchi;
        printf("j=%2d, x=%.1f, Y=%f, 真値=%f, 相対誤差=%.10f", j, x, y, shinchi ,gosa);
        puts("");
    }
    puts("");



    x = 0;
    y = 1;
    for (int j = 1; j <= 10; j++) {
        y = y + h * (3 * y / (1 + x));
        x += h;
        shinchi = pow(x + 1, 3);
        gosa = (y - shinchi) / shinchi;
        printf("j=%2d, x=%.1f, Y=%f, 真値=%f, 相対誤差=%.10f", j, x, y, shinchi ,gosa);
        puts("");
    }
    puts("");

    x = 0;
    y = 1;
    for (int j = 1; j <= 10; j++) {
        k1 = h * (3 * y / (1 + x));
        k2 = h * (3 * (y+k1) / (1 + (x+h)));
        y = y + (k1 + k2) / 2;
        x += h;
        shinchi = pow(x + 1, 3);
        gosa = (y - shinchi) / shinchi;
        printf("j=%2d, x=%.1f, Y=%f, 真値=%f, 相対誤差=%.10f", j, x, y, shinchi ,gosa);
        puts("");
    }
    puts("");

    x = 0;
    y = 1;
    for (int j = 1; j <= 10; j++) {
        k1 = h * (3 * y / (1 + x));
        k2 = h * (3 * (y+k1/2) / (1 + (x+h/2)));
        k3 = h * (3 * (y+k2/2) / (1 + (x+h/2)));
        k4 = h * (3 * (y+k3) / (1 + (x+h)));
        y = y + (k1 + 2*k2 + 2*k3 + k4) / 6;
        x += h;
        shinchi = pow(x + 1, 3);
        gosa = (y - shinchi) / shinchi;
        printf("j=%2d, x=%.1f, Y=%f, 真値=%f, 相対誤差=%.10f", j, x, y, shinchi ,gosa);
        puts("");
    }
    puts("");
}