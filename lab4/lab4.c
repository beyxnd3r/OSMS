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

int main(void) {
    int x[5] = {0, 0, 1, 1, 1};
    int y[5] = {0, 1, 1, 1, 0};
    int gold[N];

    
    printf("Последовательность Голда (X=7, Y=14):\n");
    for (int i = 0; i < N; i++) {
        gold[i] = next_bit(x) ^ next_bit(y);
        printf("%d", gold[i]);
    }

    
    printf("\n\nСдвиг | Последовательность              | Автокорреляция\n");
    printf("------+---------------------------------+------------------\n");
    int corr_ok = 1;
    for (int k = 0; k <= N; k++) {
        int same = 0;
        printf("%5d | ", k);
        for (int i = 0; i < N; i++) {
            int bit = gold[(i - k % N + N) % N];
            printf("%d", bit);
            if (gold[i] == bit) same++;
        }
        int diff = N - same;
        int num = same - diff; 
        printf(" | %3d/%d (%+.4f)\n", num, N, (double)num / N);
        if (k > 0 && k < N && num != -1) corr_ok = 0;
    }

    
    printf("\n--- Проверка свойств ---\n");

    
    int ones = 0;
    for (int i = 0; i < N; i++) ones += gold[i];
    int zeros = N - ones;
    printf("1) Сбалансированность: единиц = %d, нулей = %d -> %s\n",
           ones, zeros, (ones - zeros >= -1 && ones - zeros <= 1) ? "да" : "нет");

    
    int runs[N + 1] = {0}, total = 0;
    for (int i = 0; i < N; i++) {
        if (gold[i] == gold[(i - 1 + N) % N]) continue;
        int len = 1;
        while (len < N && gold[(i + len) % N] == gold[i]) len++;
        runs[len]++;
        total++;
    }
    printf("2) Цикличность (всего серий: %d):\n", total);
    for (int len = 1; len <= 5; len++)
        printf("   длина %d: %d (%.2f%%)\n", len, runs[len], 100.0 * runs[len] / total);

    
    printf("3) Корреляция (R(k) = -1/%d для k=1..%d): %s\n",
           N, N - 1, corr_ok ? "да" : "нет");

    return 0;
}
