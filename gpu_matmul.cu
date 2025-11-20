//
// Created by Dev Mewada on 11/12/25.
//

#include <stdio.h>
#include <stdlib.h>
#include <cuda_runtime.h>

#define TILE_SIZE 16

// Declare the kernel (defined in matmul_kernel.cu)
__global__ void matmul_tiled_kernel(int *A, int *B, int *C, int N);

void save_gpu_results(const char *filename, int *C, int N, double time_taken) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "ERROR: Could not open %s\n", filename);
        return;
    }

    fwrite(&N, sizeof(int), 1, f);
    fwrite(&time_taken, sizeof(double), 1, f);
    fwrite(C, sizeof(int), N * N, f);

    fclose(f);
    fprintf(stderr, "Saved GPU result to %s\n", filename);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <N1> [N2] [N3] ...\n", argv[0]);
        return 1;
    }

    printf("N,GPU_Time_seconds\n");

    for (int i = 1; i < argc; i++) {
        int N = atoi(argv[i]);
        if (N <= 0) continue;

        size_t size = (size_t)N * N * sizeof(int);

        // Allocate host memory
        int *h_A = (int*)malloc(size);
        int *h_B = (int*)malloc(size);
        int *h_C = (int*)malloc(size);

        if (!h_A || !h_B || !h_C) {
            fprintf(stderr, "ERROR: Memory allocation failed\n");
            free(h_A); free(h_B); free(h_C);
            continue;
        }

        // Initialize with SAME seed as CPU
        srand(123);
        for (size_t j = 0; j < (size_t)N * N; j++) {
            h_A[j] = rand() % 10;
            h_B[j] = rand() % 10;
        }

        // Allocate device memory
        int *d_A, *d_B, *d_C;
        cudaMalloc(&d_A, size);
        cudaMalloc(&d_B, size);
        cudaMalloc(&d_C, size);

        // Copy to device
        cudaMemcpy(d_A, h_A, size, cudaMemcpyHostToDevice);
        cudaMemcpy(d_B, h_B, size, cudaMemcpyHostToDevice);

        // Setup kernel
        dim3 blockDim(TILE_SIZE, TILE_SIZE);
        dim3 gridDim((N + TILE_SIZE - 1) / TILE_SIZE, (N + TILE_SIZE - 1) / TILE_SIZE);

        // Timing
        cudaEvent_t start, stop;
        cudaEventCreate(&start);
        cudaEventCreate(&stop);

        // Warm-up
        matmul_tiled_kernel<<<gridDim, blockDim>>>(d_A, d_B, d_C, N);
        cudaDeviceSynchronize();

        // Timed run
        cudaEventRecord(start);
        matmul_tiled_kernel<<<gridDim, blockDim>>>(d_A, d_B, d_C, N);
        cudaEventRecord(stop);
        cudaEventSynchronize(stop);

        float gpu_time_ms = 0;
        cudaEventElapsedTime(&gpu_time_ms, start, stop);

        // Copy result back
        cudaMemcpy(h_C, d_C, size, cudaMemcpyDeviceToHost);

        printf("%d,%.9f\n", N, gpu_time_ms / 1000.0);

        // Save GPU results
        char filename[256];
        snprintf(filename, sizeof(filename), "gpu_N%d.bin", N);
        save_gpu_results(filename, h_C, N, gpu_time_ms / 1000.0);

        // Cleanup
        cudaFree(d_A); cudaFree(d_B); cudaFree(d_C);
        cudaEventDestroy(start); cudaEventDestroy(stop);
        free(h_A); free(h_B); free(h_C);
    }

    return 0;
}