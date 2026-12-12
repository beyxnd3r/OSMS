#include <stdio.h>
#include <stdlib.h>

#define G_LEN 8
#define CRC_LEN 7
#define MAX_LEN 300

int G[G_LEN] = {1, 1, 1, 1, 1, 1, 1, 0};

void calc_crc(int frame[], int data_len, int crc[]) {
    int buf[MAX_LEN];
    int total = data_len + CRC_LEN;

    for (int i = 0; i < total; i++)
        buf[i] = frame[i];

    for (int i = 0; i < data_len; i++) {
        if (buf[i] == 1) {
            for (int j = 0; j < G_LEN; j++)
                buf[i + j] ^= G[j];
        }
    }

    for (int i = 0; i < CRC_LEN; i++)
        crc[i] = buf[data_len + i];
}

int has_error(int rem[]) {
    for (int i = 0; i < CRC_LEN; i++)
        if (rem[i] != 0) return 1;
    return 0;
}

void print_bits(int bits[], int len) {
    for (int i = 0; i < len; i++)
        printf("%d", bits[i]);
}

void run_case(int n, unsigned int seed, int out_packet[]) {
    int tx[MAX_LEN] = {0};
    int crc[CRC_LEN], rem[CRC_LEN];

    srand(seed);
    for (int i = 0; i < n; i++)
        tx[i] = rand() % 2;

    calc_crc(tx, n, crc);

    for (int i = 0; i < CRC_LEN; i++)
        tx[n + i] = crc[i];

    calc_crc(tx, n, rem);

    printf("Длина пакета N = %d бит, длина CRC = %d бит\n", n, CRC_LEN);
    printf("Порождающий полином G: ");
    print_bits(G, G_LEN);
    printf("\nДанные (%d бит): ", n);
    if (n <= 40) {
        print_bits(tx, n);
    } else {
        print_bits(tx, 32);
        printf("...");
        print_bits(tx + n - 16, 16);
    }
    printf("\nВычисленный CRC (передатчик): ");
    print_bits(crc, CRC_LEN);
    printf("\nОстаток на приемнике:         ");
    print_bits(rem, CRC_LEN);
    printf("\nОтчет приемника: %s\n",
           has_error(rem) ? "ОБНАРУЖЕНА ОШИБКА" : "ошибок не обнаружено");

    if (out_packet != NULL) {
        for (int i = 0; i < n + CRC_LEN; i++)
            out_packet[i] = tx[i];
    }
}

int main(void) {
    printf("=== Пункты 1-3 (N = 27 бит, вариант 7) ===\n");
    run_case(27, 7, NULL);

    printf("\n=== Пункт 4 (N = 250 бит) ===\n");
    int packet250[MAX_LEN];
    run_case(250, 250, packet250);

    printf("\n=== Пункт 5 (искажение по 1 биту, 0..%d) ===\n", 250 + CRC_LEN - 1);
    int total_bits = 250 + CRC_LEN;
    int detected = 0, missed = 0;
    int rx[MAX_LEN], rem[CRC_LEN];

    for (int pos = 0; pos < total_bits; pos++) {
        for (int i = 0; i < total_bits; i++)
            rx[i] = packet250[i];
        rx[pos] ^= 1;
        calc_crc(rx, 250, rem);
        if (has_error(rem))
            detected++;
        else
            missed++;
    }

    printf("Всего проверок (итераций): %d\n", total_bits);
    printf("Ошибок обнаружено:         %d\n", detected);
    printf("Ошибок не обнаружено:      %d\n", missed);
    printf("Доля обнаружения:          %.2f%%\n", 100.0 * detected / total_bits);

    return 0;
}
