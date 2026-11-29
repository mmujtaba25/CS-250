#include <algorithm>
#include <chrono>
#include <functional>
#include <print>
#include <random>
#include <string>
#include <vector>

#include "sorts.hpp"

int getRandomInt(int min, int max);
bool isSorted(const int arr[], int n);
void printArray(const int arr[], int n);
std::string formatDuration(std::chrono::steady_clock::duration elapsed);
void benchmark(const std::string &name, const std::function<void(int[], int)> &sortFunc, const std::vector<int> &original);
void benchmarkAll(const std::string &label, const std::vector<int> &input);

// MARK: Main
int main(int argc, char *argv[])
{
    int n = (argc > 1) ? std::stoi(argv[1]) : 10;

    std::vector<int> randomInput(n);
    for (int &val : randomInput)
    {
        val = getRandomInt(1, 100);
    }

    std::vector<int> ascendingInput = randomInput;
    std::sort(ascendingInput.begin(), ascendingInput.end());

    std::vector<int> descendingInput = randomInput;
    std::sort(descendingInput.begin(), descendingInput.end(), std::greater<int>());

    std::println("Benchmark (n = {})\n", n);

    benchmarkAll("Random Input", randomInput);
    benchmarkAll("Ascending Input (Sorted)", ascendingInput);
    benchmarkAll("Descending Input (Reverse-Sorted)", descendingInput);

    return 0;
}

// MARK: Helpers
int getRandomInt(int min, int max)
{
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

bool isSorted(const int arr[], int n)
{
    for (int i = 1; i < n; ++i)
    {
        if (arr[i] < arr[i - 1])
        {
            return false;
        }
    }
    return true;
}

void printArray(const int arr[], int n)
{
    for (int i = 0; i < n; ++i)
    {
        std::print("{}{}", arr[i], (i + 1 < n ? " " : ""));
    }
    std::println("");
}

std::string formatDuration(std::chrono::steady_clock::duration elapsed)
{
    double ns = std::chrono::duration<double, std::nano>(elapsed).count();
    if (ns < 1000.0)
    {
        return std::format("{:.0f} ns", ns);
    }

    double us = ns / 1000.0;
    if (us < 1000.0)
    {
        return std::format("{:.3f} us", us);
    }
    if (us < 1'000'000.0)
    {
        return std::format("{:.3f} ms ({:.0f} us)", us / 1000.0, us);
    }

    return std::format("{:.3f} s ({:.0f} us)", us / 1'000'000.0, us);
}

void benchmark(const std::string &name, const std::function<void(int[], int)> &sortFunc, const std::vector<int> &original)
{
    std::vector<int> data = original;
    int n = static_cast<int>(data.size());

    auto start = std::chrono::steady_clock::now();
    sortFunc(data.data(), n);
    auto end = std::chrono::steady_clock::now();

    bool sorted = isSorted(data.data(), n);
    std::size_t dotCount = (name.size() < 24) ? (24 - name.size()) : 3;
    std::string dots(dotCount, '.');

    std::println("{} {} {}{}", name, dots, formatDuration(end - start), sorted ? "" : " [FAILED]");

    if (!sorted)
    {
        std::print("    Failed output: ");
        printArray(data.data(), n);
    }
}

void benchmarkAll(const std::string &label, const std::vector<int> &input)
{
    std::println("{}\n", label);
    benchmark("  Bubble Sort", BubbleSort::sort, input);
    benchmark("  Selection Sort", SelectionSort::sort, input);
    benchmark("  Insertion Sort", InsertionSort::sort, input);
    benchmark("  Merge Sort", MergeSort::sort, input);
    benchmark("  Quick Sort", QuickSort::sort, input);
    std::println();
}
