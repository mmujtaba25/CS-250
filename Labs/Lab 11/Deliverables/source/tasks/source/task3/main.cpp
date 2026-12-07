#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <print>
#include <random>
#include <string>

#include "sorts.hpp"

constexpr uint32_t maxValue = 100;

struct SortAverages
{
    double counting = 0.0;
    double radix = 0.0;
    double heap = 0.0;
};

template <typename Operation>
double timeInMicroseconds(Operation &&operation)
{
    const std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    operation();
    return std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count();
}

uint32_t getRandomInt(uint32_t min, uint32_t max)
{
    static std::mt19937 rng(std::random_device{}());
    return std::uniform_int_distribution<uint32_t>(min, max)(rng);
}

template <std::size_t N>
void measureSorts(const std::array<uint32_t, N> &input, int trials, double &countingAverage, double &radixAverage, double &heapAverage)
{
    std::array<uint32_t, N> work;

    work = input;
    countingAverage += timeInMicroseconds([&] { //
        CountingSort::sort<maxValue>(work);
    });
    countingAverage /= trials;

    work = input;
    radixAverage += timeInMicroseconds([&] { //
        RadixSort::sort(work);
    });
    radixAverage /= trials;

    work = input;
    heapAverage += timeInMicroseconds([&] { //
        HeapSort::sort(work);
    });
    heapAverage /= trials;
}

template <std::size_t N>
void benchmark(int trials, SortAverages &random, SortAverages &ascending, SortAverages &descending)
{
    random = {};
    ascending = {};
    descending = {};

    std::array<uint32_t, N> randomInput{};
    for (int trial = 0; trial < trials; ++trial)
    {
        // fill RANDOM
        for (uint32_t &value : randomInput)
            value = getRandomInt(1, maxValue);

        // fill ASCENDING
        std::array<uint32_t, N> ascendingInput = randomInput;
        std::sort(ascendingInput.begin(), ascendingInput.end());

        // fill DESCENDING
        std::array<uint32_t, N> descendingInput = ascendingInput;
        std::reverse(descendingInput.begin(), descendingInput.end());

        measureSorts(randomInput, trials, random.counting, random.radix, random.heap);
        measureSorts(ascendingInput, trials, ascending.counting, ascending.radix, ascending.heap);
        measureSorts(descendingInput, trials, descending.counting, descending.radix, descending.heap);
    }
}

void printSummaryRow(std::size_t size, double counting, double radix, double heap)
{
    std::println("| {:>5} | {:>13.3f} us | {:>10.3f} us | {:>9.3f} us |", size, counting, radix, heap);
}

void printInputOrderReport(const std::string &title, const SortAverages &averages100, const SortAverages &averages1000, const SortAverages &averages10000)
{
    std::println("{}:\n", title);
    std::println("| {:>5} | {:>16} | {:>13} | {:>12} |", "n", "Counting Sort", "Radix Sort", "Heap Sort");
    std::println("| {:-^5} | {:-^16} | {:-^13} | {:-^12} |", "", "", "", "");
    printSummaryRow(100, averages100.counting, averages100.radix, averages100.heap);
    printSummaryRow(1000, averages1000.counting, averages1000.radix, averages1000.heap);
    printSummaryRow(10000, averages10000.counting, averages10000.radix, averages10000.heap);
    std::println();
}

int main()
{
    constexpr int trials = 100;

    SortAverages random100{}, ascending100{}, descending100{};
    SortAverages random1000{}, ascending1000{}, descending1000{};
    SortAverages random10000{}, ascending10000{}, descending10000{};

    benchmark<100>(trials, random100, ascending100, descending100);
    benchmark<1000>(trials, random1000, ascending1000, descending1000);
    benchmark<10000>(trials, random10000, ascending10000, descending10000);

    printInputOrderReport("RANDOM", random100, random1000, random10000);
    printInputOrderReport("ASCENDING", ascending100, ascending1000, ascending10000);
    printInputOrderReport("DESCENDING", descending100, descending1000, descending10000);
}
