#include <chrono>
#include <cstdio>

#define N 100000000 // 100M. 2.4G of mem for 3 * 100M longs

void init(long *A, long *B) {
    for (int i = 0; i < N; i++) {
        A[i] = i;
        B[i] = i;
    }
}

void add_gpu(long *A, long *B, long *C) {
    for (int i = 0; i < N; i++) {
        C[i] = A[i] + B[i];
    }
}

int main() {
    long *A = (long *)malloc(sizeof(long) * N);
    long *B = (long *)malloc(sizeof(long) * N);
    long *C = (long *)malloc(sizeof(long) * N);

    init(A, B);

    auto start = std::chrono::steady_clock::now();

    add_gpu(A, B, C);

    auto end = std::chrono::steady_clock::now();
    auto duration = end - start;

    printf("%d items added in %f seconds.\n", N, duration.count() / 1e9);

    free(A);
    free(B);
    free(C);
}
