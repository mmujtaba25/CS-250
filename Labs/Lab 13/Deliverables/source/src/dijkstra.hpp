#pragma once

#include <algorithm>
#include <expected>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#include "graph/graph.hpp"

template <typename T>
std::expected<std::pair<std::optional<long>, std::vector<T>>, std::string_view> dijkstra(const Graph<T> &graph, const T &source, const T &target)
{
    if (!graph.hasVertex(source))
        return std::unexpected("Source vertex is missing.");

    if (!graph.hasVertex(target))
        return std::unexpected("Target vertex is missing.");

    for (const typename Graph<T>::Edge &edge : graph.edges())
        if (edge.weight < 0)
            return std::unexpected("Dijkstra requires nonnegative weights.");

    std::unordered_map<T, T> previous;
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

        // The target's distance is final once it is the cheapest pending vertex.
        if (vertex == target)
            break;

        // explore the neighbors of the current vertex
        for (const typename Graph<T>::Edge &edge : graph.edges())
        {
            // skip if not a neighbor of the current vertex
            if (edge.from != vertex || edge.weight > std::numeric_limits<long>::max() - cost)
                continue;

            // try reaching its destination through this vertex.
            // combine weights: A(4) and [A to B](3) gives B(7)
            const long candidate = cost + edge.weight;

            std::optional<long> &best = best_distances.at(edge.to);
            if (!best || candidate < *best)
            {
                // remember which vertex gave us this cheaper route.
                previous.insert_or_assign(edge.to, vertex);
                best = candidate;
                pending.emplace(candidate, edge.to);
            }
        }
    }

    const std::optional<long> distance = best_distances.at(target);
    std::vector<T> path;
    if (distance)
    {
        // follow predecessors from target to source, then put the path in travel order.
        for (T vertex = target; vertex != source; vertex = previous.at(vertex))
            path.push_back(vertex);
        path.push_back(source);
        std::reverse(path.begin(), path.end());
    }

    return std::make_pair(distance, std::move(path));
}
