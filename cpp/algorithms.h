#pragma once
#include <string>
#include <vector>
#include "common/visualization_events.h"

namespace av {

// Sorting: sorts `a` in place and records each step.
void bubbleSort(std::vector<int>& a, Recorder& r);
void selectionSort(std::vector<int>& a, Recorder& r);
void insertionSort(std::vector<int>& a, Recorder& r);
void mergeSort(std::vector<int>& a, Recorder& r);
void quickSort(std::vector<int>& a, Recorder& r);
void heapSort(std::vector<int>& a, Recorder& r);

// Searching: returns the found index or -1. binarySearch requires sorted input.
int linearSearch(const std::vector<int>& a, int target, Recorder& r);
int binarySearch(const std::vector<int>& a, int target, Recorder& r);

} // namespace av
