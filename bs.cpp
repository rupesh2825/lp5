#include <iostream>
#include <omp.h>

using namespace std;

// Function Declarations
void sequentialBubbleSort(int *, int);
void parallelBubbleSort(int *, int);
void swapValues(int &, int &);

// --------------------------------------------------
// Sequential Bubble Sort
// --------------------------------------------------
void sequentialBubbleSort(int *a, int n)
{
    int swapped;

    for (int i = 0; i < n; i++)
    {
        swapped = 0;

        for (int j = 0; j < n - 1; j++)
        {
            if (a[j] > a[j + 1])
            {
                swapValues(a[j], a[j + 1]);
                swapped = 1;
            }
        }

        // If no swapping occurs
        if (!swapped)
            break;
    }
}

// --------------------------------------------------
// Parallel Bubble Sort using OpenMP
// Odd-Even Transposition Method
// --------------------------------------------------
void parallelBubbleSort(int *a, int n)
{
    int swapped;

    for (int i = 0; i < n; i++)
    {
        swapped = 0;

        // Even phase / Odd phase
        int first = i % 2;

#pragma omp parallel for shared(a)
        for (int j = first; j < n - 1; j += 2)
        {
            if (a[j] > a[j + 1])
            {
                swapValues(a[j], a[j + 1]);
                swapped = 1;
            }
        }

        // If already sorted
        if (!swapped)
            break;
    }
}

// --------------------------------------------------
// Swap Function
// --------------------------------------------------
void swapValues(int &a, int &b)
{
    int temp;
    temp = a;
    a = b;
    b = temp;
}

// --------------------------------------------------
// Main Function
// --------------------------------------------------
int main()
{
    int n;

    cout << "Enter total number of elements: ";
    cin >> n;

    // Dynamic memory allocation
    int *arr1 = new int[n];
    int *arr2 = new int[n];

    cout << "Enter elements:\n";

    for (int i = 0; i < n; i++)
    {
        cin >> arr1[i];

        // Copy same array for parallel sorting
        arr2[i] = arr1[i];
    }

    // --------------------------------------------------
    // Sequential Bubble Sort
    // --------------------------------------------------
    double start_time = omp_get_wtime();

    sequentialBubbleSort(arr1, n);

    double end_time = omp_get_wtime();

    cout << "\nSequential Bubble Sort Result:\n";

    for (int i = 0; i < n; i++)
    {
        cout << arr1[i] << " ";
    }

    cout << "\nTime taken by Sequential Bubble Sort: "
         << end_time - start_time << " seconds\n";

    // --------------------------------------------------
    // Parallel Bubble Sort
    // --------------------------------------------------
    start_time = omp_get_wtime();

    parallelBubbleSort(arr2, n);

    end_time = omp_get_wtime();

    cout << "\nParallel Bubble Sort Result:\n";

    for (int i = 0; i < n; i++)
    {
        cout << arr2[i] << " ";
    }

    cout << "\nTime taken by Parallel Bubble Sort: "
         << end_time - start_time << " seconds\n";

    // Free allocated memory
    delete[] arr1;
    delete[] arr2;

    return 0;
}