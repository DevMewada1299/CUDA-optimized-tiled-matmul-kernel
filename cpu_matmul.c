//
// Created by Dev Mewada on 11/12/25.
//
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

static double now_seconds(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

void matmul_optimized(int *A, int *B, int *C, int N) {
    int TILE_SIZE = 64;
    memset(C, 0, (size_t)N * N * sizeof(int));

    for (int ii = 0; ii < N; ii += TILE_SIZE) {
        for (int kk = 0; kk < N; kk += TILE_SIZE) {
            for (int jj = 0; jj < N; jj += TILE_SIZE) {
                int i_end = (ii + TILE_SIZE < N) ? ii + TILE_SIZE : N;
                int k_end = (kk + TILE_SIZE < N) ? kk + TILE_SIZE : N;
                int j_end = (jj + TILE_SIZE < N) ? jj + TILE_SIZE : N;

                for (int i = ii; i < i_end; i++) {
                    for (int k = kk; k < k_end; k++) {
                        int a_ik = A[i*N + k];
                        for (int j = jj; j < j_end; j++) {
                            C[i*N + j] += a_ik * B[k*N + j];
                        }
                    }
                }
            }
        }
    }
}

void save_results(const char *filename, int *A, int *B, int *C, int N, double time_taken) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "ERROR: Could not open %s\n", filename);
        return;
    }

    fwrite(&N, sizeof(int), 1, f);
    fwrite(&time_taken, sizeof(double), 1, f);
    fwrite(A, sizeof(int), N * N, f);
    fwrite(B, sizeof(int), N * N, f);
    fwrite(C, sizeof(int), N * N, f);

    fclose(f);
    fprintf(stderr, "Saved to %s\n", filename);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <N1> [N2] [N3] ...\n", argv[0]);
        return 1;
    }

    printf("N,CPU_Time_seconds\n");

    for (int i = 1; i < argc; i++) {
        int N = atoi(argv[i]);
        if (N <= 0) continue;

        size_t size = (size_t)N * N * sizeof(int);
        int *A = (int*)malloc(size);
        int *B = (int*)malloc(size);
        int *C = (int*)malloc(size);

        if (!A || !B || !C) {
            fprintf(stderr, "ERROR: Memory allocation failed for N=%d\n", N);
            free(A); free(B); free(C);
            continue;
        }

        // Initialize with fixed seed
        srand(123);
        for (size_t j = 0; j < (size_t)N * N; j++) {
            A[j] = rand() % 10;
            B[j] = rand() % 10;
        }

        // Benchmark
        double t0 = now_seconds();
        matmul_optimized(A, B, C, N);
        double t1 = now_seconds();
        double time_taken = t1 - t0;

        printf("%d,%.9f\n", N, time_taken);

        // Save results
        char filename[256];
        snprintf(filename, sizeof(filename), "cpu_N%d.bin", N);
        save_results(filename, A, B, C, N, time_taken);

        free(A); free(B); free(C);
    }

    return 0;
}