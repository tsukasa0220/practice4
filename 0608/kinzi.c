#include <stdio.h>
#include <math.h>
#define MAX_LEN 3

void iterative(double s[MAX_LEN][MAX_LEN + 1], int len, int cnt); 

int main(void) 
{
    double x[4] = {0.5, 1.0, 1.5, 2.0},
           f[4] = {0.125, 1.000, 3.375, 8.000},
           s[MAX_LEN][MAX_LEN + 1],
           sum_x[MAX_LEN + MAX_LEN -1] = {0}, 
           sum_f[MAX_LEN + MAX_LEN -1] = {0};
    int m = 4, len = 2;

    for (int i = 0; i < (MAX_LEN+MAX_LEN-1); i++) {
        for (int j = 0; j < m; j++) {
            sum_x[i] += pow(x[j], i);
            sum_f[i] += pow(x[j], i) * f[j];
        } 
    }

    for (int i = 0; i < len; i++) {
        for (int j = 0; j < len; j++) {
            s[i][j] = sum_x[i + j];
        }
        s[i][len] = sum_f[i];
    }

    for (int i = 0; i < len; i++) {
        iterative(s, len, i);
    }

    printf("最小2乗近似1次式：%.3f\n", s[1][len]*1.2+s[0][len]);

    len++;
    for (int i = 0; i < len; i++) {
        for (int j = 0; j < len; j++) {
            s[i][j] = sum_x[i + j];
        }
        s[i][len] = sum_f[i];
    }

    for (int i = 0; i < len; i++) {
        iterative(s, len, i);
    }

    printf("最小2乗近似2次式：%.3f\n", s[2][len]*pow(1.2,2)+s[1][len]*1.2+s[0][len]);

    return 0;
}

void iterative(double s[MAX_LEN][MAX_LEN + 1], int len, int cnt)
{   
    int maxLine = cnt;
    double max = fabs(s[cnt][cnt]);
    double tmp[MAX_LEN + 1];
    double waru_kazu, kakeru;

    for (int i = cnt + 1; i < len; i++) {
        if (fabs(s[i][cnt]) > max) {
            max = fabs(s[i][cnt]);
            maxLine = i;
        }
    }
    for (int j = cnt; j < len + 1; j++) {
        tmp[j] = s[cnt][j];
        s[cnt][j] = s[maxLine][j];
        s[maxLine][j] = tmp[j];
    }

    waru_kazu = s[cnt][cnt];
    for (int j = 0; j < len + 1; j++) {
        s[cnt][j] /= waru_kazu; 
    }

    for (int i = 0; i < len; i++) {
        if (i != cnt) {
            kakeru = s[i][cnt];
            for (int j = 0; j < len + 1; j++) {
                s[i][j] -= (kakeru * s[cnt][j]);
            }
        }
    }
}