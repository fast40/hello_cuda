#include <chrono>
#include <cstdio>

// #define N 100000000 // 100M. 2.4G of mem for 3 * 100M longs
#define N 100000000

void init(long *A, long *B) {
    for (int i = 0; i < N; i++) {
        A[i] = i;
        B[i] = i;
    }
}

void add_cpu(long *A, long *B, long *C) {
    for (int i = 0; i < N; i++) {
        C[i] = A[i] + B[i];
    }
}

__global__ void add_gpu(long *A, long *B, long *C) {
    int index = blockIdx.x * blockDim.x + threadIdx.x;

    if (index < N) {
        C[index] = A[index] + B[index];
    }
}

void test_gpu() {
    long *A;
    long *B;
    long *C;

    cudaMallocManaged(&A, N * sizeof(long));
    cudaMallocManaged(&B, N * sizeof(long));
    cudaMallocManaged(&C, N * sizeof(long));

    init(A, B);

    int device;

    cudaGetDevice(&device);

    cudaMemLocation location = {.type = cudaMemLocationTypeDevice, .id = device};

    cudaMemPrefetchAsync(A, N * sizeof(long), location, 0);
    cudaMemPrefetchAsync(B, N * sizeof(long), location, 0);
    cudaMemPrefetchAsync(C, N * sizeof(long), location, 0);

    auto start = std::chrono::steady_clock::now();

    add_gpu<<<(N + 1023) / 1024, 1024>>>(A, B, C);

    cudaDeviceSynchronize();

    auto end = std::chrono::steady_clock::now();
    auto duration = end - start;

    printf("%d items added on gpu in %f seconds.\n", N, duration.count() / 1e9);

    cudaFree(A);
    cudaFree(B);
    cudaFree(C);
}

void test_cpu() {
    long *A = (long *)malloc(N * sizeof(long));
    long *B = (long *)malloc(N * sizeof(long));
    long *C = (long *)malloc(N * sizeof(long));

    init(A, B);

    auto start = std::chrono::steady_clock::now();

    add_cpu(A, B, C);

    cudaDeviceSynchronize();

    auto end = std::chrono::steady_clock::now();
    auto duration = end - start;

    printf("%d items added on cpu in %f seconds.\n", N, duration.count() / 1e9);

    cudaFree(A);
    cudaFree(B);
    cudaFree(C);
}

int main() {
    test_cpu();
    test_gpu();

    return 0;
}
