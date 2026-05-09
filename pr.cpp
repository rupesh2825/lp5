#include <iostream>
#include <vector>
#include <omp.h>
#include <climits>

using namespace std;

// --------------------------------------
// Minimum using Parallel Reduction
// --------------------------------------
void min_reduction(vector<int>& arr)
{
    int min_value = INT_MAX;

#pragma omp parallel for reduction(min:min_value)
    for (int i = 0; i < arr.size(); i++)
    {
        if (arr[i] < min_value)
        {
            min_value = arr[i];
        }
    }

    cout << "Minimum Value : " << min_value << endl;
}

// --------------------------------------
// Maximum using Parallel Reduction
// --------------------------------------
void max_reduction(vector<int>& arr)
{
    int max_value = INT_MIN;

#pragma omp parallel for reduction(max:max_value)
    for (int i = 0; i < arr.size(); i++)
    {
        if (arr[i] > max_value)
        {
            max_value = arr[i];
        }
    }

    cout << "Maximum Value : " << max_value << endl;
}

// --------------------------------------
// Sum using Parallel Reduction
// --------------------------------------
void sum_reduction(vector<int>& arr)
{
    int sum = 0;

#pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < arr.size(); i++)
    {
        sum += arr[i];
    }

    cout << "Sum : " << sum << endl;
}

// --------------------------------------
// Average using Parallel Reduction
// --------------------------------------
void average_reduction(vector<int>& arr)
{
    int sum = 0;

#pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < arr.size(); i++)
    {
        sum += arr[i];
    }

    double avg = (double)sum / arr.size();

    cout << "Average : " << avg << endl;
}

// --------------------------------------
// Main Function
// --------------------------------------
int main()
{
    vector<int> arr;

    int n, value;

    cout << "Enter number of elements: ";
    cin >> n;

    cout << "Enter elements:\n";

    for (int i = 0; i < n; i++)
    {
        cin >> value;
        arr.push_back(value);
    }

    cout << "\nParallel Reduction Results:\n";

    min_reduction(arr);
    max_reduction(arr);
    sum_reduction(arr);
    average_reduction(arr);

    return 0;
}