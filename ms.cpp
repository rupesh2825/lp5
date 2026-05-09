#include <iostream>
#include <stdlib.h>
#include <omp.h>

using namespace std;

// Function Declarations
void sequentialMergeSort(int a[], int low, int high);
void parallelMergeSort(int a[], int low, int high);
void mergeArray(int a[], int low, int mid, int high);

// --------------------------------------------------
// Merge Function
// --------------------------------------------------
void mergeArray(int a[], int low, int mid, int high)
{
    int temp[1000];

    int i = low;
    int j = mid + 1;
    int k = 0;

    // Merge two sorted arrays
    while (i <= mid && j <= high)
    {
        if (a[i] < a[j])
        {
            temp[k++] = a[i++];
        }
        else
        {
            temp[k++] = a[j++];
        }
    }

    // Remaining elements of left half
    while (i <= mid)
    {
        temp[k++] = a[i++];
    }

    // Remaining elements of right half
    while (j <= high)
    {
        temp[k++] = a[j++];
    }

    // Copy back to original array
    for (i = low, j = 0; i <= high; i++, j++)
    {
        a[i] = temp[j];
    }
}

// --------------------------------------------------
// Sequential Merge Sort
// --------------------------------------------------
void sequentialMergeSort(int a[], int low, int high)
{
    if (low < high)
    {
        int mid = (low + high) / 2;

        sequentialMergeSort(a, low, mid);
        sequentialMergeSort(a, mid + 1, high);

        mergeArray(a, low, mid, high);
    }
}

// --------------------------------------------------
// Parallel Merge Sort using OpenMP
// --------------------------------------------------
void parallelMergeSort(int a[], int low, int high)
{
    if (low < high)
    {
        int mid = (low + high) / 2;

#pragma omp parallel sections
        {
#pragma omp section
            {
                parallelMergeSort(a, low, mid);
            }

#pragma omp section
            {
                parallelMergeSort(a, mid + 1, high);
            }
        }

        mergeArray(a, low, mid, high);
    }
}

// --------------------------------------------------
// Main Function
// --------------------------------------------------
int main()
{
    int n, i;

    cout << "Enter total number of elements: ";
    cin >> n;

    int *arr1 = new int[n];
    int *arr2 = new int[n];

    cout << "Enter elements:\n";

    for (i = 0; i < n; i++)
    {
        cin >> arr1[i];

        // Copy same array for parallel sorting
        arr2[i] = arr1[i];
    }

    double start_time, end_time;
    double seq_time, par_time;

    // --------------------------------------------------
    // Sequential Merge Sort
    // --------------------------------------------------
    start_time = omp_get_wtime();

    sequentialMergeSort(arr1, 0, n - 1);

    end_time = omp_get_wtime();

    seq_time = end_time - start_time;

    cout << "\nSequential Merge Sort Result:\n";

    for (i = 0; i < n; i++)
    {
        cout << arr1[i] << " ";
    }

    cout << "\nSequential Time: "
         << seq_time << " seconds\n";

    // --------------------------------------------------
    // Parallel Merge Sort
    // --------------------------------------------------
    start_time = omp_get_wtime();

#pragma omp parallel
    {
#pragma omp single
        {
            parallelMergeSort(arr2, 0, n - 1);
        }
    }

    end_time = omp_get_wtime();

    par_time = end_time - start_time;

    cout << "\nParallel Merge Sort Result:\n";

    for (i = 0; i < n; i++)
    {
        cout << arr2[i] << " ";
    }

    cout << "\nParallel Time: "
         << par_time << " seconds\n";

    // Free memory
    delete[] arr1;
    delete[] arr2;

    return 0;
}