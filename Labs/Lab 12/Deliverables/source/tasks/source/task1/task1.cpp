#include <print>
#include <ranges>

#include "graph.hpp"

int main()
{
    std::println("Topological sort (predefined graph)\n");
    Graph<int> graph(GraphType::Directed);
    for (int v : std::views::iota(1, 9))
        graph.addVertex(v);

    struct Edge { int from, to; };
    const Edge edges[] = {
        {1, 2}, {1, 5}, {2, 6}, {6, 3}, {3, 4},
        {3, 7}, {6, 7}, {7, 4}, {7, 8}, {4, 8}
    };
    for (const Edge &edge : edges)
        graph.addEdge(edge.from, edge.to);

    std::println("{} vertices | {} directed edges\n", graph.vertexCount(), graph.edgeCount());

    // Show the original degrees before applying Kahn's algorithm.
    std::println("| {:>6} | {:>9} | {:>10} |", "Vertex", "In-degree", "Out-degree");
    std::println("| {:-^6} | {:-^9} | {:-^10} |", "", "", "");
    for (int v : graph.vertices())
        std::println("| {:>6} | {:>9} | {:>10} |", v, *graph.inDegree(v), *graph.outDegree(v));

    const std::expected<Graph<int>::VertexList, std::string_view> order = graph.topologicalSort();
    if (!order)
    {
        std::println("{}", order.error());
        return 1;
    }
    std::print("\nTopological ordering:");
    for (int v : *order)
        std::print(" {}", v);
    std::println();
}
