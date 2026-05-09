#include <iostream>
#include <cuda_runtime.h>

using namespace std;

// --------------------------------------------------
// CUDA Kernel for Matrix Multiplication
// --------------------------------------------------
__global__ void matmul(int* A, int* B, int* C, int N)
{
    int Row = blockIdx.y * blockDim.y + threadIdx.y;
    int Col = blockIdx.x * blockDim.x + threadIdx.x;

    if (Row < N && Col < N)
    {
        int sum = 0;

        for (int k = 0; k < N; k++)
        {
            sum += A[Row * N + k] * B[k * N + Col];
        }

        C[Row * N + Col] = sum;
    }
}

// --------------------------------------------------
// Main Function
// --------------------------------------------------
int main()
{
    // Small matrix size for safe execution
    int N = 4;

    int size = N * N * sizeof(int);

    // Host arrays
    int *A, *B, *C;

    // Device arrays
    int *dev_A, *dev_B, *dev_C;

    // Allocate Host Memory
    A = new int[N * N];
    B = new int[N * N];
    C = new int[N * N];

    // Initialize matrices
    cout << "Enter Matrix A (" << N << "x" << N << "):\n";

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            cin >> A[i * N + j];
        }
    }

    cout << "\nEnter Matrix B (" << N << "x" << N << "):\n";

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            cin >> B[i * N + j];
        }
    }

    // Allocate Device Memory
    cudaMalloc((void**)&dev_A, size);
    cudaMalloc((void**)&dev_B, size);
    cudaMalloc((void**)&dev_C, size);

    // Copy matrices from Host to Device
    cudaMemcpy(dev_A, A, size, cudaMemcpyHostToDevice);
    cudaMemcpy(dev_B, B, size, cudaMemcpyHostToDevice);

    // Define Block and Grid Size
    dim3 dimBlock(16, 16);

    dim3 dimGrid(
        (N + dimBlock.x - 1) / dimBlock.x,
        (N + dimBlock.y - 1) / dimBlock.y
    );

    // Launch CUDA Kernel
    matmul<<<dimGrid, dimBlock>>>(dev_A, dev_B, dev_C, N);

    // Check CUDA Errors
    cudaError_t err = cudaGetLastError();

    if (err != cudaSuccess)
    {
        cout << "CUDA Error: "
             << cudaGetErrorString(err) << endl;

        return 1;
    }

    // Copy Result back to Host
    cudaMemcpy(C, dev_C, size, cudaMemcpyDeviceToHost);

    // Print Result Matrix
    cout << "\nMatrix Multiplication Result:\n";

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            cout << C[i * N + j] << " ";
        }

        cout << endl;
    }

    // Free Device Memory
    cudaFree(dev_A);
    cudaFree(dev_B);
    cudaFree(dev_C);

    // Free Host Memory
    delete[] A;
    delete[] B;
    delete[] C;

    return 0;
}