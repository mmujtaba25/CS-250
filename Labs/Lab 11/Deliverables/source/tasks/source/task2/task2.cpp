#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <print>
#include <random>
#include <string_view>

#include "sorts.hpp"

constexpr uint32_t maxValue = 100;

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
void benchmark(int trials, double &countingAverage, double &radixAverage, double &heapAverage)
{
    std::array<uint32_t, N> input{};
    std::array<uint32_t, N> work{};
    double countingTotal = 0.0;
    double radixTotal = 0.0;
    double heapTotal = 0.0;

    for (int trial = 0; trial < trials; ++trial)
    {
        for (uint32_t &value : input)
            value = getRandomInt(1, maxValue);

        work = input;
        countingTotal += timeInMicroseconds([&] { //
            CountingSort::sort<maxValue>(work);
        });

        work = input;
        radixTotal += timeInMicroseconds([&] { //
            RadixSort::sort(work);
        });

        work = input;
        heapTotal += timeInMicroseconds([&] { //
            HeapSort::sort(work);
        });
    }

    countingAverage = countingTotal / trials;
    radixAverage = radixTotal / trials;
    heapAverage = heapTotal / trials;
}

void printTiming(std::size_t size, double measured)
{
    std::println("=: n = {}", size);
    std::println("measured = {:.3f} us", measured);
}

void printReport(std::string_view title, double average100, double average1000, double average10000)
{
    std::println("[ {} ]\n", title);
    printTiming(100, average100);
    printTiming(1000, average1000);
    printTiming(10000, average10000);
    std::println();
}

void printSummaryRow(std::size_t size, double counting, double radix, double heap)
{
    std::println("| {:>5} | {:>13.3f} us | {:>10.3f} us | {:>9.3f} us |", size, counting, radix, heap);
}

int main()
{
    constexpr int trials = 100;

    struct SortAverages
    {
        double counting;
        double radix;
        double heap;
    };

    SortAverages averages100{};
    SortAverages averages1000{};
    SortAverages averages10000{};

    benchmark<100>(trials, averages100.counting, averages100.radix, averages100.heap);
    benchmark<1000>(trials, averages1000.counting, averages1000.radix, averages1000.heap);
    benchmark<10000>(trials, averages10000.counting, averages10000.radix, averages10000.heap);

    std::println("Trials per input size: {}\n", trials);
    printReport("COUNTING SORT", averages100.counting, averages1000.counting, averages10000.counting);
    printReport("RADIX SORT", averages100.radix, averages1000.radix, averages10000.radix);
    printReport("HEAP SORT", averages100.heap, averages1000.heap, averages10000.heap);

    std::println("| {:>5} | {:>16} | {:>13} | {:>12} |", "n", "Counting Sort", "Radix Sort", "Heap Sort");
    std::println("| {:-^5} | {:-^16} | {:-^13} | {:-^12} |", "", "", "", "");
    printSummaryRow(100, averages100.counting, averages100.radix, averages100.heap);
    printSummaryRow(1000, averages1000.counting, averages1000.radix, averages1000.heap);
    printSummaryRow(10000, averages10000.counting, averages10000.radix, averages10000.heap);
    std::println("");
}
