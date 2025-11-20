CC = gcc
NVCC = nvcc

CFLAGS = -Wall -Wextra -O3 -march=native
NVCCFLAGS = -O3 -arch=sm_89

SIZES = 64 128 256 512 1024 2048

all: cpu_matmul gpu_matmul_naive gpu_matmul verify

cpu_matmul: cpu_matmul.c
	$(CC) $(CFLAGS) -o cpu_matmul cpu_matmul.c

gpu_matmul_naive: gpu_matmul_naive.cu matmul_kernel_naive.cu
	$(NVCC) $(NVCCFLAGS) -o gpu_matmul_naive gpu_matmul_naive.cu matmul_kernel_naive.cu

gpu_matmul: gpu_matmul.cu matmul_kernel.cu
	$(NVCC) $(NVCCFLAGS) -o gpu_matmul gpu_matmul.cu matmul_kernel.cu

verify: verify.c
	$(CC) $(CFLAGS) -o verify verify.c

# Run individual benchmarks
run-cpu: cpu_matmul
	@echo "Running CPU..."
	./cpu_matmul $(SIZES) > cpu_results.csv

run-gpu-naive: gpu_matmul_naive
	@echo "Running GPU Naive..."
	./gpu_matmul_naive $(SIZES) > gpu_naive_results.csv

run-gpu-tiled: gpu_matmul
	@echo "Running GPU Tiled..."
	./gpu_matmul $(SIZES) > gpu_tiled_results.csv

# Verify each GPU implementation
verify-naive: verify
	@echo "Verifying GPU Naive vs CPU..."
	./verify $(SIZES) > verification_naive.csv

verify-tiled: verify
	@echo "Verifying GPU Tiled vs CPU..."
	./verify $(SIZES) > verification_tiled.csv

# Run everything
run-all: run-cpu run-gpu-naive run-gpu-tiled
	@echo "All benchmarks complete!"

verify-all: verify-naive verify-tiled
	@echo "All verifications complete!"

clean:
	rm -f cpu_matmul gpu_matmul_naive gpu_matmul verify *.csv *.bin

.PHONY: all run-cpu run-gpu-naive run-gpu-tiled verify-naive verify-tiled run-all verify-all clean