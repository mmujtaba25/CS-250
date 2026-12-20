#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <print>
#include <string>
#include <vector>

template <std::size_t N>
void showTable(const std::array<std::string, N> &headings, const std::vector<std::array<std::string, N>> &rows)
{
    // calculate the width of each column
    std::array<std::size_t, N> widths{};
    for (std::size_t i = 0; i < N; ++i)
    {
        widths[i] = headings[i].size();
        for (const std::array<std::string, N> &row : rows)
            widths[i] = std::max(widths[i], row[i].size());
    }

    // generate the border string
    std::string border = "+";
    for (std::size_t width : widths)
        border += std::string(width + 2, '-') + "+";

    // print heading
    std::println("{}", border);
    for (std::size_t i = 0; i < N; ++i)
        std::print("| {:^{}} ", headings[i], widths[i]);
    std::println("|");

    // print contents
    std::println("{}", border);
    for (const std::array<std::string, N> &row : rows)
    {
        for (std::size_t i = 0; i < N; ++i)
            std::print("| {:>{}} ", row[i], widths[i]);
        std::println("|");
    }
    std::println("{}", border);
}
