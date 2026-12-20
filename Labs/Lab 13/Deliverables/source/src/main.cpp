#include <cstdio>
#include <expected>
#include <format>
#include <iostream>
#include <sstream>
#include <optional>
#include <print>
#include <string_view>
#include <utility>
#include <vector>

#include "dijkstra.hpp"
#include "graph/input.hpp"

int main(int argc, char *argv[])
{
    if (argc > 2 || (argc == 2 && std::string_view(argv[1]) != "--example"))
    {
        std::println(stderr, "Usage: {} [--example]", argv[0]);
        return 1;
    }

    // example input sequence
    std::istringstream example("4\n3\n1 3 5\n3 4\n1 2 7\n1\n4\n");
    std::istream &in = argc == 2 ? example : std::cin;

    std::println("Dijkstra's algorithm (directed graph)\n");

    const std::optional<Graph<int>> graph = readGraph(in);
    if (!graph)
        return 1;

    int source, target;
    const int vertices = static_cast<int>(graph->vertexCount());

    std::println();

    if (!readNumber(in, std::format("Source vertex [1 to {}]", vertices), source, 1, vertices) ||
        !readNumber(in, std::format("Target vertex [1 to {}]", vertices), target, 1, vertices))
        return 1;

    const auto result = dijkstra(*graph, source, target);
    if (!result)
    {
        std::println(stderr, "{}", result.error());
        return 1;
    }

    const std::optional<long> &distance = result->first;
    const std::vector<int> &path = result->second;
    if (!distance)
    {
        std::println("\nShortest distance: INF");
        std::println("No path from {} to {}.", source, target);
        return 0;
    }

    std::println("\nShortest distance: {}", *distance);
    std::print("Shortest path: {}", path.front());
    for (std::size_t i = 1; i < path.size(); ++i)
        std::print(" -> {}", path[i]);
    std::println();
}
