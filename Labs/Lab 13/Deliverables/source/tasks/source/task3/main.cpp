#include <algorithm>
#include <array>
#include <cstdio>
#include <expected>
#include <format>
#include <print>
#include <string>
#include <string_view>
#include <vector>

#include "bellman_ford.hpp"
#include "table.hpp"

void showPasses(const bellman_ford::Result<int> &result)
{
    for (std::size_t i = 0; i < result.passes.size(); ++i)
    {
        std::println("\nPass {}", i + 1);
        if (result.passes[i].empty())
        {
            std::println("  No distances improved.");
            break;
        }

        std::vector<std::array<std::string, 4>> rows;
        for (const bellman_ford::Relaxation<int> &change : result.passes[i])
        {
            rows.push_back({
                std::format("{} -> {}", change.edge.from, change.edge.to),
                std::format("{:+}", change.edge.weight),
                change.oldDistance ? std::to_string(*change.oldDistance) : "INF",
                std::to_string(change.newDistance) //
            });
        }
        showTable<4>({"Edge", "Weight", "Old", "New"}, rows);
    }
}

int main()
{
    // given graph
    Graph<int> graph;
    graph.addEdge(0, 1, 1);
    graph.addEdge(1, 2, 1);
    graph.addEdge(2, 3, 3);
    graph.addEdge(3, 4, -3);
    graph.addEdge(4, 0, -3);

    const int source = 0;
    const auto result = bellman_ford::run(graph, source);
    if (!result)
    {
        std::println(stderr, "{}", result.error());
        return 1;
    }

    std::println("Source: {}\n\nInitial distances", source);
    std::vector<int> vertices(graph.vertices().begin(), graph.vertices().end());
    std::sort(vertices.begin(), vertices.end());
    std::vector<std::array<std::string, 2>> initial;
    for (int vertex : vertices)
        initial.push_back({std::to_string(vertex), vertex == source ? "0" : "INF"});
    showTable<2>({"Vertex", "Distance"}, initial);
    showPasses(*result);

    if (result->extraRelaxation)
    {
        std::print("\nNegative cycle found: {}", source);
        for (const Graph<int>::Edge &edge : graph.edges())
            std::print(" -> {}", edge.to);
        std::println();
    }
    else
        std::println("No negative cycle is reachable from 0.");
    return 0;
}
