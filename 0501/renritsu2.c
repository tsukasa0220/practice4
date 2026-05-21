#include <stdio.h>
#include <stdlib.h>
#define MAX_LEN 100

void change(double a[MAX_LEN][MAX_LEN + 1], int cnt, int n);
void waru(double a[MAX_LEN][MAX_LEN + 1], int cnt, int n);
void hiku(double a[MAX_LEN][MAX_LEN + 1], int cnt, int n);

int main(int argc, char *argv[]) 
{
    FILE *fp;
    char *fname;
    int n;
    double m[MAX_LEN][MAX_LEN + 1];

    if (argc < 2) {
        printf("ファイルが指定されていません\n"); 
        exit(1);
    }

    for (int f = 1; f < argc; f++) {
        fname = argv[f];
        printf("ファイル名：%s\n", fname);

        fp = fopen(fname, "rb");
        if (fp == NULL) {
            printf("ファイルが開けません\n"); 
            exit(1);
        }

        fscanf(fp, "%d", &n);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                fscanf(fp, "%lf", &m[i][j]);
            }
        }

        for (int i = 0; i < n; i++) {
            fscanf(fp, "%lf", &m[i][n]);
        }

        fclose(fp);
        
        printf("拡大行列M\n");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                printf("%4.1f ", m[i][j]);
            }
            printf("| %4.1f\n", m[i][n]);
        }

        for (int i = 0; i < n; i++) {
            change(m, i, n);
            waru(m, i, n);
            hiku(m, i, n);
        }

        printf("Ans.\n");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                printf("%4.1f ", m[i][j]);
            }
            printf("| %7.4f\n", m[i][n]);
        }

        putchar('\n');
    }

    return 0;
}

void change(double a[MAX_LEN][MAX_LEN + 1], int cnt, int n) {
    int maxLine = cnt;
    double max = abs(a[cnt][cnt]);
    double tmp[MAX_LEN + 1];

    for (int i = cnt + 1; i < n; i++) {
        if (abs(a[i][cnt]) > max) {
            max = abs(a[i][cnt]);
            maxLine = i;
        }
    }

    for (int j = cnt; j < n + 1; j++) {
        tmp[j] = a[cnt][j];
        a[cnt][j] = a[maxLine][j];
        a[maxLine][j] = tmp[j];
    }
}

void waru(double a[MAX_LEN][MAX_LEN + 1], int cnt, int n) {
    double waru_kazu = a[cnt][cnt];
    for (int j = 0; j < n + 1; j++) {
        a[cnt][j] /= waru_kazu; 
    }
}

void hiku(double a[MAX_LEN][MAX_LEN + 1], int cnt, int n) {
    for (int i = 0; i < n; i++) {
        if (i == cnt) {
            continue;
        }
        double kakeru = a[i][cnt];
        for (int j = 0; j < n + 1; j++) {
            a[i][j] -= (kakeru * a[cnt][j]);
        }
    }
}