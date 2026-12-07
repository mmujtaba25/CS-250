#pragma once

#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <vector>

// MARK: Counting Sort
namespace CountingSort
{
    // Input values must be in [0, MaxValue].
    template <uint32_t MaxValue, std::size_t N>
    void sort(std::array<uint32_t, N> &arr)
    {
        if (arr.empty())
        {
            return;
        }

        std::array<std::size_t, static_cast<std::size_t>(MaxValue) + 1> counts{};

        for (uint32_t value : arr)
        {
            if (value > MaxValue)
            {
                throw std::out_of_range("Counting Sort value exceeds MaxValue");
            }
            counts[value]++;
        }

        // Convert frequencies to cumulative counts.
        for (std::size_t i = 1; i < counts.size(); ++i)
        {
            counts[i] += counts[i - 1];
        }

        std::vector<uint32_t> output(N);
        // Traverse right to left to keep equal values in their original order.
        for (auto it = arr.rbegin(); it != arr.rend(); ++it)
        {
            const uint32_t value = *it;
            counts[value]--;
            output[counts[value]] = value;
        }

        std::copy(output.begin(), output.end(), arr.begin());
    }
}

// MARK: Radix Sort
namespace RadixSort
{
    template <std::size_t N>
    void sort(std::array<uint32_t, N> &arr)
    {
        if (N <= 1)
        {
            return;
        }

        constexpr uint32_t base = 10;
        const uint32_t maxValue = *std::max_element(arr.begin(), arr.end());
        std::vector<uint32_t> output(N);

        for (uint32_t place = 1; maxValue / place > 0; place *= base)
        {
            std::array<std::size_t, base> counts{};
            for (uint32_t value : arr)
            {
                counts[(value / place) % base]++;
            }

            for (std::size_t digit = 1; digit < counts.size(); ++digit)
            {
                counts[digit] += counts[digit - 1];
            }

            // Traverse right to left to preserve the order from earlier passes.
            for (auto it = arr.rbegin(); it != arr.rend(); ++it)
            {
                const uint32_t value = *it;
                const uint32_t digit = (value / place) % base;
                counts[digit]--;
                output[counts[digit]] = value;
            }

            std::copy(output.begin(), output.end(), arr.begin());

            // Stop after the most significant digit before multiplying place again.
            if (maxValue / place < base)
            {
                break;
            }
        }
    }
}

// MARK: Heap Sort
namespace HeapSort
{
    template <typename T>
    concept Numeric = (std::integral<T> || std::floating_point<T>) &&
                      std::same_as<T, std::remove_cv_t<T>>;

    template <Numeric T>
    class MinHeap
    {
    public:
        explicit MinHeap(std::size_t capacity) : values(1) { values.reserve(capacity + 1); }

        void push(T value)
        {
            values.push_back(value);
            for (std::size_t child = values.size() - 1; child > 1; child /= 2)
            {
                const std::size_t parent = child / 2;
                if (values[parent] <= values[child])
                {
                    break;
                }
                std::iter_swap(values.begin() + parent, values.begin() + child);
            }
        }

        std::optional<T> top() const
        {
            if (values.size() == 1)
                return std::nullopt;
            return values[1];
        }

        std::optional<T> pop()
        {
            const auto minimum = top();
            if (!minimum)
            {
                return std::nullopt;
            }

            values[1] = values.back();
            values.pop_back();
            const std::size_t size = values.size() - 1;

            // Only indices through size / 2 have children.
            for (std::size_t parent = 1; parent <= size / 2;)
            {
                std::size_t child = 2 * parent;
                if (child < size && values[child + 1] < values[child])
                {
                    ++child;
                }
                if (values[parent] <= values[child])
                {
                    break;
                }
                std::iter_swap(values.begin() + parent, values.begin() + child);
                parent = child;
            }
            return minimum;
        }

    private:
        std::vector<T> values; // Index 0 is unused.
    };

    template <std::size_t N>
    void sort(std::array<uint32_t, N> &arr)
    {
        if (N <= 1)
        {
            return;
        }

        MinHeap<uint32_t> heap(N);
        for (uint32_t value : arr)
            heap.push(value);

        for (uint32_t &value : arr)
            value = heap.pop().value();
    }
}
