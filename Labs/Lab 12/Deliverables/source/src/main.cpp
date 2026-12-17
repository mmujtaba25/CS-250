#include <print>
#include <ranges>

#include "input.hpp"

int main()
{
    std::println("Connected components (undirected graph)\n");
    Graph<int> graph;
    if (!readGraph(graph, false))
        return 1;

    const std::optional<Graph<int>::Components> result = graph.connectedComponents();
    if (!result)
        return 1;
        
    const Graph<int>::Components &components = *result;
    std::println("\n{} vertices | {} edges", graph.vertexCount(), graph.edgeCount());
    std::println("The graph is {}connected.", components.size() == 1 ? "" : "not ");
    std::println("Number of connected components: {}\n", components.size());

    for (std::size_t i : std::views::iota(std::size_t{0}, components.size()))
    {
        std::print("Component {}:", i + 1);
        for (int v : components[i])
            std::print(" {}", v);
        if (components[i].size() == 1 && graph.outDegree(components[i].front()) == 0)
            std::print(" (isolated)");
        std::println();
    }
}
