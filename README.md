# Matrix Multiplication Performance Analysis

## Experiment Overview
In this experiment, we sweep across different Matrix sizes ranging from $2 \times 2$ to $8192 \times 8192$. We calculate and compare execution timings for four distinct implementations:
1.  **CPU Naive**
2.  **CPU Optimized**
3.  **GPU Naive**
4.  **GPU Optimized (Tiled)**

**Hardware Environment:** All experiments were conducted on an A100 GPU.

---

## Implementations

### 1. Naive CPU
This implementation utilizes the standard CPU matrix multiplication code.

### 2. Optimized CPU
The optimized CPU version focuses on cache performance. Instead of calculating matrix $C$ one element at a time, it breaks matrices $A$, $B$, and $C$ into small, fixed-size blocks called "tiles" and performs multiplication tile by tile.

### 3. Naive GPU
This version of the matrix multiplication kernel does not utilize shared memory or other optimization techniques.

### 4. Optimized GPU (Tiled)
This version utilizes a tiled approach leveraging shared memory for improved performance.

---

## Performance Results

### CPU Timings (Seconds)
| Matrix Size (N) | Naive CPU  | Optimized CPU  |
| :--- | :--- | :--- |
| 2 | 4.32e-07 | 0.000000 |
| 4 | 3.45e-07 | 0.000000 |
| 8 | 4.27e-07 | 0.000000 |
| 16 | 1.382e-06 | 0.000002 |
| 32 | 6.908e-06 | 0.000004 |
| 64 | 4.8503e-05 | 0.000023 |
| 128 | 0.000385893 | 0.000184 |
| 256 | 0.003506444 | 0.001743 |
| 512 | 0.028909331 | 0.014982 |
| 1024 | 0.260629303 | 0.121332 |
| 2048 | 2.458286943 | 0.983433 |
| 4096 | 24.175147691 | 7.843503 |
| 8192 | 214.123692978 | 64.246189 |

### GPU Timings (Seconds)
| Matrix Size (N) | Naive GPU  | Optimized GPU  |
| :--- | :--- | :--- |
| 2 | 0.000006 | 0.000007 |
| 4 | 0.000004 | 0.000005 |
| 8 | 0.000005 | 0.000005 |
| 16 | 0.000006 | 0.000006 |
| 32 | 0.000006 | 0.000006 |
| 64 | 0.000007 | 0.000007 |
| 128 | 0.000010 | 0.000010 |
| 256 | 0.000029 | 0.000024 |
| 512 | 0.000156 | 0.000123 |
| 1024 | 0.001161 | 0.000900 |
| 2048 | 0.009158 | 0.007062 |
| 4096 | 0.122588 | 0.091419 |
| 8192 | 1.010830 | 0.771793 |

---

## Observations

### CPU Analysis
* The optimized version outperforms the regular version by a significant margin.
* The data indicates that $N=32$ is the crossover point where the optimized version begins to beat the unoptimized version.

### GPU Analysis
* **Small Sizes ($N \le 128$):** Both kernels are dominated by launch overhead and perform similarly. The naive kernel may appear slightly faster at very small sizes ($N \le 4$).
* **Large Sizes ($N \ge 256$):** The tiled implementation with shared memory consistently outperforms the naive approach by approximately 21-34%.
* **Throughput:** Performance peaks at approximately 2.43 TFLOP/s at $N=2048$. At very large $N$, gains persist, but throughput flattens due to memory/bandwidth effects.