#include <stdio.h>
#include <stdlib.h>
#define I 3
#define J 4

void print(double m[I][J]);
void change(double m[I][J], int cnt);
void waru(double m[I][J], int cnt);
void hiku(double m[I][J], int cnt);

int main(void) 
{
    double m[I][J] = {{2, 4, 6, 62}, 
                      {1, 1, 1, 15}, 
                      {1, 1, 0,  8}};

    puts("拡大行列M");
    print(m);

    for (int i = 0; i < I; i++) {
        change(m, i);
        waru(m, i);
        hiku(m, i);
    }

    puts("ガウス・ジョルダンの消去法を適応後");
    print(m);

    return 0;
}

void print(double m[I][J]) {
    for (int i = 0; i < I; i++) {
        for (int j = 0; j < J; j++) {
            printf("%.1f ", m[i][j]);
        }
        putchar('\n');
    }
    putchar('\n');
    
}

void change(double m[I][J], int cnt) {
    int maxLine = cnt;
    double max = m[cnt][cnt];
    double tmp[J];

    for (int i = cnt + 1; i < I; i++) {
        if (abs(m[i][cnt]) > max) {
            max = abs(m[i][cnt]);
            maxLine = i;
        }
    }

    for (int j = cnt; j < J; j++) {
        tmp[j] = m[cnt][j];
        m[cnt][j] = m[maxLine][j];
        m[maxLine][j] = tmp[j];
    }
}

void waru(double m[I][J], int cnt) {
    double waru_kazu = m[cnt][cnt];
    for (int j = 0; j < J; j++) {
        m[cnt][j] /= waru_kazu; 
    }
}

void hiku(double m[I][J], int cnt) {
    for (int i = 0; i < I; i++) {
        if (i == cnt) {
            continue;
        }
        double kakeru = m[i][cnt];
        for (int j = 0; j < J; j++) {
            m[i][j] -= (kakeru * m[cnt][j]);
        }
    }
}