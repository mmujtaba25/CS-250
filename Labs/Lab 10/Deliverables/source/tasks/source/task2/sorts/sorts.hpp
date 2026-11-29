#pragma once

namespace BubbleSort
{
    void sort(int arr[], int n);
}

namespace SelectionSort
{
    void sort(int arr[], int n);
}

namespace InsertionSort
{
    void sort(int arr[], int n);
}

namespace MergeSort
{
    void merge(int arr[], int left, int mid, int right);
    void sortRecursive(int arr[], int left, int right);
    void sort(int arr[], int n);
}

namespace QuickSort
{
    int selectPivotIndex(int arr[], int low, int high);
    int partition(int arr[], int low, int high);
    void sortRecursive(int arr[], int low, int high);
    void sort(int arr[], int n);
}