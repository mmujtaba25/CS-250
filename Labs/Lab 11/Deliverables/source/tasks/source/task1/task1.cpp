#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <print>
#include <random>
#include <string>
#include <utility>

#include "sorts.hpp"

uint32_t getRandomInt(uint32_t min, uint32_t max);
template <std::size_t N>
void printArray(const std::string &title, const std::array<uint32_t, N> &arr);

template <typename Operation>
std::chrono::duration<double, std::micro> timeInMicroseconds(Operation &&operation)
{
    const auto start = std::chrono::steady_clock::now();
    std::forward<Operation>(operation)();
    const auto end = std::chrono::steady_clock::now();
    return end - start;
}

// MARK: Main
int main()
{
    constexpr std::size_t n = 10;
    constexpr uint32_t maxValue = 100;
    std::array<uint32_t, n> input{};
    for (uint32_t &value : input)
    {
        value = getRandomInt(1, maxValue);
    }

    printArray("Input   ", input);

    auto countingInput = input;
    auto radixInput = input;
    auto heapInput = input;

    const auto countingElapsed = timeInMicroseconds([&] { //
        CountingSort::sort<maxValue>(countingInput);
    });

    const auto radixElapsed = timeInMicroseconds([&] { //
        RadixSort::sort(radixInput);
    });

    const auto heapElapsed = timeInMicroseconds([&] { //
        HeapSort::sort(heapInput);
    });

    std::println();

    printArray("Counting", countingInput);
    printArray("Radix   ", radixInput);
    printArray("Heap    ", heapInput);

    std::println();

    std::println("> Counting Sort: {:.3f} us", countingElapsed.count());
    std::println("> Radix Sort: {:.3f} us", radixElapsed.count());
    std::println("> Heap Sort : {:.3f} us", heapElapsed.count());

    return 0;
}

// MARK: Helpers
uint32_t getRandomInt(uint32_t min, uint32_t max)
{
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<uint32_t> dist(min, max);
    return dist(rng);
}

template <std::size_t N>
void printArray(const std::string &title, const std::array<uint32_t, N> &arr)
{
    std::print("{}: [", title);
    for (std::size_t i = 0; i < arr.size(); ++i)
    {
        std::print("{:>3}{}", arr[i], i + 1 < arr.size() ? " " : "");
    }
    std::println("]");
}
