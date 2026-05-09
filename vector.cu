#include <iostream>
#include <cuda_runtime.h>

using namespace std;

// -----------------------------------
// CUDA Kernel
// -----------------------------------
__global__ void addVectors(int* A, int* B, int* C, int n)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < n)
    {
        C[i] = A[i] + B[i];
    }
}

// -----------------------------------
// Main Function
// -----------------------------------
int main()
{
    int n = 10;

    int size = n * sizeof(int);

    int *A, *B, *C;

    // Normal CPU memory allocation
    A = new int[n];
    B = new int[n];
    C = new int[n];

    // Initialize vectors
    for (int i = 0; i < n; i++)
    {
        A[i] = i;
        B[i] = i * 2;
    }

    int *dev_A, *dev_B, *dev_C;

    // Allocate GPU memory
    cudaError_t err;

    err = cudaMalloc((void**)&dev_A, size);

    if (err != cudaSuccess)
    {
        cout << "CUDA Error: "
             << cudaGetErrorString(err) << endl;

        return 1;
    }

    cudaMalloc((void**)&dev_B, size);
    cudaMalloc((void**)&dev_C, size);

    // Copy Host to Device
    cudaMemcpy(dev_A, A, size, cudaMemcpyHostToDevice);
    cudaMemcpy(dev_B, B, size, cudaMemcpyHostToDevice);

    // Launch Kernel
    addVectors<<<1, n>>>(dev_A, dev_B, dev_C, n);

    // Check Kernel Error
    err = cudaGetLastError();

    if (err != cudaSuccess)
    {
        cout << "Kernel Error: "
             << cudaGetErrorString(err) << endl;

        return 1;
    }

    // Copy back to CPU
    cudaMemcpy(C, dev_C, size, cudaMemcpyDeviceToHost);

    // Print Result
    cout << "Vector Addition Result:\n";

    for (int i = 0; i < n; i++)
    {
        cout << C[i] << " ";
    }

    cout << endl;

    // Free Memory
    cudaFree(dev_A);
    cudaFree(dev_B);
    cudaFree(dev_C);

    delete[] A;
    delete[] B;
    delete[] C;

    return 0;
}