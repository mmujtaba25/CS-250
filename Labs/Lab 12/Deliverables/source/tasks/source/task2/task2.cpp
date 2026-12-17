#include <print>

#include "input.hpp"

int main()
{
    std::println("Topological sort (directed graph)\n");
    Graph<int> graph(GraphType::Directed);
    if (!readGraph(graph, true))
        return 1;

    std::println("\n{} vertices | {} edges", graph.vertexCount(), graph.edgeCount());

    // A cycle leaves vertices with positive in-degree after the queue empties.
    const std::expected<Graph<int>::VertexList, std::string_view> order = graph.topologicalSort();
    if (!order)
    {
        std::println("{}", order.error());
        return 0;
    }

    std::print("Topological ordering:");
    for (int v : *order)
        std::print(" {}", v);
    std::println();
}
