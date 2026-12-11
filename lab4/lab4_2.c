#include <stdio.h>

#define N 31

int next_bit(int r[5]) {
    int out = r[4];
    int feedback = r[1] ^ r[4];
    for (int i = 4; i > 0; i--)
        r[i] = r[i - 1];
    r[0] = feedback;
    return out;
}

void make_gold(int x[5], int y[5], int out[N]) {
    for (int i = 0; i < N; i++)
        out[i] = next_bit(x) ^ next_bit(y);
}

int main(void) {
    int x1[5] = {0, 0, 1, 1, 1}, y1[5] = {0, 1, 1, 1, 0};
    int x2[5] = {0, 1, 0, 0, 0}, y2[5] = {0, 1, 0, 0, 1};
    int g1[N], g2[N];

    make_gold(x1, y1, g1);
    make_gold(x2, y2, g2);

    printf("Код 1 (X=7, Y=14): ");
    for (int i = 0; i < N; i++) printf("%d", g1[i]);

    printf("\nКод 2 (X=8, Y=9):  ");
    int same = 0;
    for (int i = 0; i < N; i++) {
        printf("%d", g2[i]);
        if (g1[i] == g2[i]) same++;
    }

    int diff = N - same;
    printf("\n\nСовпадения: %d, несовпадения: %d\n", same, diff);
    printf("Взаимная корреляция: %d/%d (%+.4f)\n", same - diff, N, (double)(same - diff) / N);
    return 0;
}
