#include <cstdio>
#include <expected>
#include <format>
#include <iostream>
#include <sstream>
#include <optional>
#include <print>
#include <string_view>
#include <unordered_map>

#include "dijkstra.hpp"
#include "graph/input.hpp"

int main(int argc, char *argv[])
{
    if (argc > 2 || (argc == 2 && std::string_view(argv[1]) != "--example"))
    {
        std::println(stderr, "Usage: {} [--example]", argv[0]);
        return 1;
    }

    std::istringstream example("4\n3\n1 3 5\n3 4\n1 2 7\n1\n");
    std::istream &in = argc == 2 ? example : std::cin;

    std::println("Dijkstra's algorithm (directed graph)\n");

    const std::optional<Graph<int>> graph = readGraph(in);
    if (!graph)
        return 1;

    int source;
    const int vertices = static_cast<int>(graph->vertexCount());

    std::println();

    if (!readNumber(in, std::format("Source vertex [1 to {}]", vertices), source, 1, vertices))
        return 1;

    const std::expected<std::unordered_map<int, std::optional<long>>, std::string_view> result = dijkstra(*graph, source);
    if (!result)
    {
        std::println(stderr, "{}", result.error());
        return 1;
    }

    const std::unordered_map<int, std::optional<long>> &distances = *result;
    std::println("\nShortest distances from vertex {}\n", source);
    for (int i = 0; i < vertices; ++i)
    {
        const int vertex = i + 1;
        const std::optional<long> &distance = distances.at(vertex);
        if (distance)
            std::println("{} -> {}    {}", source, vertex, *distance);
        else
            std::println("{} -> {}    INF", source, vertex);
    }
}
