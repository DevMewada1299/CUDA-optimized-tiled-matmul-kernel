//
// Created by Dev Mewada on 11/12/25.
//
#include <stdio.h>
#include <stdlib.h>

int load_cpu_result(const char *filename, int **C, int *N, double *time) {
    FILE *f = fopen(filename, "rb");
    if (!f) return 0;

    int dummy_n;
    double dummy_time;
    fread(&dummy_n, sizeof(int), 1, f);
    fread(&dummy_time, sizeof(double), 1, f);

    // Skip A and B matrices
    fseek(f, 2 * dummy_n * dummy_n * sizeof(int), SEEK_CUR);

    // Read C matrix
    *N = dummy_n;
    *time = dummy_time;
    *C = (int*)malloc(dummy_n * dummy_n * sizeof(int));
    fread(*C, sizeof(int), dummy_n * dummy_n, f);

    fclose(f);
    return 1;
}

int load_gpu_result(const char *filename, int **C, int *N, double *time) {
    FILE *f = fopen(filename, "rb");
    if (!f) return 0;

    fread(N, sizeof(int), 1, f);
    fread(time, sizeof(double), 1, f);

    *C = (int*)malloc((*N) * (*N) * sizeof(int));
    fread(*C, sizeof(int), (*N) * (*N), f);

    fclose(f);
    return 1;
}

int verify_results(int *C_cpu, int *C_gpu, int N) {
    int errors = 0;
    for (int i = 0; i < N * N; i++) {
        if (C_cpu[i] != C_gpu[i]) {
            if (errors < 10) {
                printf("  Mismatch at index %d: CPU=%d, GPU=%d\n", i, C_cpu[i], C_gpu[i]);
            }
            errors++;
        }
    }
    return errors;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <N1> [N2] [N3] ...\n", argv[0]);
        return 1;
    }

    printf("N,Status,Errors,CPU_Time,GPU_Time,Speedup\n");

    for (int i = 1; i < argc; i++) {
        int N = atoi(argv[i]);
        if (N <= 0) continue;

        char cpu_file[256], gpu_file[256];
        snprintf(cpu_file, sizeof(cpu_file), "cpu_N%d.bin", N);
        snprintf(gpu_file, sizeof(gpu_file), "gpu_N%d.bin", N);

        int *C_cpu = NULL, *C_gpu = NULL;
        int N_cpu, N_gpu;
        double cpu_time, gpu_time;

        if (!load_cpu_result(cpu_file, &C_cpu, &N_cpu, &cpu_time)) {
            fprintf(stderr, "ERROR: Could not load %s\n", cpu_file);
            continue;
        }

        if (!load_gpu_result(gpu_file, &C_gpu, &N_gpu, &gpu_time)) {
            fprintf(stderr, "ERROR: Could not load %s\n", gpu_file);
            free(C_cpu);
            continue;
        }

        if (N_cpu != N_gpu) {
            fprintf(stderr, "ERROR: Size mismatch for N=%d\n", N);
            free(C_cpu); free(C_gpu);
            continue;
        }

        fprintf(stderr, "Verifying N=%d...\n", N);
        int errors = verify_results(C_cpu, C_gpu, N);

        if (errors == 0) {
            fprintf(stderr, "  SUCCESS! No errors.\n");
            printf("%d,PASS,0,%.9f,%.9f,%.2fx\n", N, cpu_time, gpu_time, cpu_time/gpu_time);
        } else {
            fprintf(stderr, "  FAILED! %d errors found.\n", errors);
            printf("%d,FAIL,%d,%.9f,%.9f,%.2fx\n", N, errors, cpu_time, gpu_time, cpu_time/gpu_time);
        }

        free(C_cpu); free(C_gpu);
    }

    return 0;
}