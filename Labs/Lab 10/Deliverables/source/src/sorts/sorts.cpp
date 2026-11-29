#include <vector>

// MARK: Bubble Sort
namespace BubbleSort
{
    void sort(int arr[], int n)
    {
        for (int i = 0; i < n - 1; ++i)
        {
            bool swapped = false;
            for (int j = 0; j < n - i - 1; ++j)
            {
                if (arr[j] > arr[j + 1])
                {
                    std::swap(arr[j], arr[j + 1]);
                    swapped = true;
                }
            }
            if (!swapped)
            {
                break;
            }
        }
    }
}

// MARK: Selection Sort
namespace SelectionSort
{
    void sort(int arr[], int n)
    {
        for (int i = 0; i < n - 1; ++i)
        {
            int minIdx = i;
            for (int j = i + 1; j < n; ++j)
            {
                if (arr[j] < arr[minIdx])
                {
                    minIdx = j;
                }
            }
            if (minIdx != i)
            {
                std::swap(arr[i], arr[minIdx]);
            }
        }
    }
}

// MARK: Insertion Sort
namespace InsertionSort
{
    void sort(int arr[], int n)
    {
        for (int i = 1; i < n; ++i)
        {
            int key = arr[i];
            int j = i - 1;
            while (j >= 0 && arr[j] > key)
            {
                arr[j + 1] = arr[j];
                --j;
            }
            arr[j + 1] = key;
        }
    }
}

// MARK: Merge Sort
namespace MergeSort
{
    void merge(int arr[], int left, int mid, int right)
    {
        int n1 = mid - left + 1;
        int n2 = right - mid;

        std::vector<int> leftArr(n1);
        std::vector<int> rightArr(n2);

        for (int i = 0; i < n1; ++i)
        {
            leftArr[i] = arr[left + i];
        }
        for (int j = 0; j < n2; ++j)
        {
            rightArr[j] = arr[mid + 1 + j];
        }

        int i = 0, j = 0, k = left;
        while (i < n1 && j < n2)
        {
            if (leftArr[i] <= rightArr[j])
            {
                arr[k++] = leftArr[i++];
            }
            else
            {
                arr[k++] = rightArr[j++];
            }
        }

        while (i < n1)
        {
            arr[k++] = leftArr[i++];
        }
        while (j < n2)
        {
            arr[k++] = rightArr[j++];
        }
    }

    void sortRecursive(int arr[], int left, int right)
    {
        if (left >= right)
        {
            return;
        }
        int mid = left + (right - left) / 2;
        sortRecursive(arr, left, mid);
        sortRecursive(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }

    void sort(int arr[], int n)
    {
        if (n <= 1)
        {
            return;
        }
        sortRecursive(arr, 0, n - 1);
    }
}

// MARK: Quick Sort
namespace QuickSort
{
    int selectPivotIndex(int arr[], int low, int high)
    {
        int mid = low + (high - low) / 2;
        if ((arr[low] <= arr[mid] && arr[mid] <= arr[high]) ||
            (arr[high] <= arr[mid] && arr[mid] <= arr[low]))
        {
            return mid;
        }
        if ((arr[mid] <= arr[low] && arr[low] <= arr[high]) ||
            (arr[high] <= arr[low] && arr[low] <= arr[mid]))
        {
            return low;
        }
        return high;
    }

    int partition(int arr[], int low, int high)
    {
        int pivotIdx = selectPivotIndex(arr, low, high);
        std::swap(arr[pivotIdx], arr[high]);
        int pivot = arr[high];

        int i = low - 1;
        for (int j = low; j < high; ++j)
        {
            if (arr[j] <= pivot)
            {
                ++i;
                std::swap(arr[i], arr[j]);
            }
        }
        std::swap(arr[i + 1], arr[high]);
        return i + 1;
    }

    void sortRecursive(int arr[], int low, int high)
    {
        if (low >= high)
        {
            return;
        }
        int pivotPos = partition(arr, low, high);
        sortRecursive(arr, low, pivotPos - 1);
        sortRecursive(arr, pivotPos + 1, high);
    }

    void sort(int arr[], int n)
    {
        if (n <= 1)
        {
            return;
        }
        sortRecursive(arr, 0, n - 1);
    }
}
