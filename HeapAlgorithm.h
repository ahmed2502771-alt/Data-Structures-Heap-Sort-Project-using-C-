#ifndef HEAPALGORITHM_H
#define HEAPALGORITHM_H

#include <vector>
using namespace std;

struct Step
{
    vector<int> values;
    int heapSize;
    int first;
    int second;
};

vector<Step> heapSort(vector<int> arr);

#endif#pragma once
