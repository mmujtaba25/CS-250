#pragma once

#include <expected>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#include "graph.hpp"

template <typename T>
std::expected<std::unordered_map<T, std::optional<long>>, std::string_view> dijkstra(const Graph<T> &graph, const T &source)
{
    if (!graph.hasVertex(source))
        return std::unexpected("Source vertex is missing.");

    for (const typename Graph<T>::Edge &edge : graph.edges())
        if (edge.weight < 0)
            return std::unexpected("Dijkstra requires nonnegative weights.");

    std::unordered_map<T, std::optional<long>> best_distances;
    for (const T &vertex : graph.vertices())
        best_distances.emplace(vertex, std::nullopt);

    // _E = {distance from source, vertex}, smallest first
    using _E = std::pair<long, T>;
    std::priority_queue<_E, std::vector<_E>, std::greater<_E>> pending;
    // std::greater<std::pair<long, T>>: first compare by distance, then by vertex if distances are equal

    // start at the source
    best_distances[source] = 0;
    pending.emplace(0, source);

    while (!pending.empty())
    {
        // take the cheapest route waiting to be explored
        const long cost = pending.top().first;
        const T vertex = pending.top().second;
        pending.pop();

        // skip if we already found a better route to this vertex
        if (cost > *best_distances.at(vertex))
            continue;

        // explore the neighbors of the current vertex
        for (const typename Graph<T>::Edge &edge : graph.edges())
        {
            // skip if not a neighbor of the current vertex
            if (edge.from != vertex || edge.weight > std::numeric_limits<long>::max() - cost)
                continue;

            // try reaching its destination through this vertex.
            // combine weights: A(4) and [A to B](3) gives B(7)
            const long candidate = cost + edge.weight;

            // The first finite route improves infinity. Later routes must be cheaper.
            std::optional<long> &best = best_distances.at(edge.to);
            if (!best || candidate < *best)
            {
                best = candidate;
                pending.emplace(candidate, edge.to);
            }
        }
    }

    return best_distances;
}
