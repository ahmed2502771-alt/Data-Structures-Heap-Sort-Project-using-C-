// Heap_Algorithm.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
using namespace std;

#include "HeapAlgorithm.h"
#include <utility>

void heapify(vector<int>& arr, int n, int i, vector<Step>& steps)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest])
        largest = left;

    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != i)
    {
        swap(arr[i], arr[largest]);

        steps.push_back({ arr, n, i, largest });

        heapify(arr, n, largest, steps);
    }
}

vector<Step> heapSort(vector<int> arr)
{
    vector<Step> steps;
    int n = (int)arr.size();

    steps.push_back({ arr, n, -1, -1 });

    for (int i = n / 2 - 1; i >= 0; i--)
    {
        heapify(arr, n, i, steps);
    }

    for (int i = n - 1; i > 0; i--)
    {
        swap(arr[0], arr[i]);

        steps.push_back({ arr, i, 0, i });

        heapify(arr, i, 0, steps);
    }

    steps.push_back({ arr, 0, -1, -1 });

    return steps;
}

