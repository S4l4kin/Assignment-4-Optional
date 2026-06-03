# Parallel Programming

**Åbo Akademi University, Information Technology Department**

**Instructor: Alireza Olama**

## Homework Assignment 4: Optimizing Matrix Multiplication in C++

**Due Date**: 31/05/2026

**Points**: 100

---

### Task 1
I am not sure what I did wrong, or maybe it is just my hardware, no matter the block_size I did not see a increase in performance, usually it resulted in running slower than the naive solution. But from my tests block_size of 64 caused the least performance loss

### Task 2
For my hardware I found that OMP_NUM_THREADS of 4 yielded the best result, and had bigger speedups as the sizes of the matrixes increased.

### Performance Measurement table:

| Test Case | Dimensions (m × n × p) | Naive Time (s) | Blocked Time (s) | Parallel Time (s) | Blocked Speedup | Parallel Speedup |
|-----------|------------------------|----------------|------------------|-------------------|-----------------|------------------|
| 0         | 64x64x64               | 0.000579959    | 0.00141523       | 0.000540829       | 0.409797x       | 1.07235x         |
| 1         | 128x64x128             | 0.00276523     | 0.00941577       | 0.00164599        | 0.293681x       | 1.67998x         |
| 2         | 100x128x56             | 0.00197337     | 0.00393161       | 0.00154423        | 0.501922x       | 1.27789x         |
| 3         | 128x64x128             | 0.0071317      | 0.0123944        | 0.00348026        | 0.575398x       | 2.04919x         |
| 4         | 32x128x32              | 0.00046889     | 0.00108778       | 0.00046155        | 0.431053x       | 1.0159x          |
| 5         | 200x100x256            | 0.021566       | 0.0533294        | 0.00897992        | 0.404393x       | 2.40159x         |
| 6         | 256x256x256            | 0.149978       | 0.221313         | 0.073618          | 0.677673x       | 2.03724x         |
| 7         | 256x300x256            | 0.139749       | 0.171278         | 0.0644767         | 0.815918x       | 2.16743x         |
| 8         | 64x128x64              | 0.00394642     | 0.00917446       | 0.00163739        | 0.430153x       | 2.41019x         |
| 9         | 256x256x257            | 0.128063       | 0.181834         | 0.0329704         | 0.704285x       | 3.88418x         |

