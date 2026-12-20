#pragma once

#include <expected>
#include <optional>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "graph/graph.hpp"

namespace bellman_ford
{
    // how an edge lowered the cost of reaching its destination
    template <typename T>
    struct Relaxation
    {
        typename Graph<T>::Edge edge;
        std::optional<long> oldDistance;
        long newDistance;
    };

    template <typename T>
    struct Result
    {
        // best costs found so far
        std::unordered_map<T, std::optional<long>> distances;

        // history of all the passes
        std::vector<std::vector<Relaxation<T>>> passes;

        // first improvement found during the final check
        std::optional<Relaxation<T>> extraRelaxation;
    };

    template <typename T>
    std::expected<Result<T>, std::string_view> run(const Graph<T> &graph, const T &source)
    {
        if (!graph.hasVertex(source))
            return std::unexpected("Source vertex is missing.");

        Result<T> result;

        // initialize all to std::nullopt
        for (const T &vertex : graph.vertices())
            result.distances.emplace(vertex, std::nullopt);

        // cost of reaching itself = zero
        result.distances.at(source) = 0;

        // scan all edges up to V - 1 times
        for (std::size_t pass = 1; pass < graph.vertexCount(); ++pass)
        {
            std::vector<Relaxation<T>> &changes = result.passes.emplace_back();
            for (const typename Graph<T>::Edge &edge : graph.edges())
            {
                const std::optional<long> &from = result.distances.at(edge.from);

                // skip edges whose starting vertex is unreachable so far
                if (!from)
                    continue;

                // add the edge weight to the cost of reaching its starting vertex
                const long candidate = *from + edge.weight;
                std::optional<long> &to = result.distances.at(edge.to);

                // accept the route if the destination has no known cost or the new cost is lower
                if (!to || candidate < *to)
                {
                    // update
                    changes.push_back({edge, to, candidate});
                    to = candidate;
                }
            }

            // stop when a complete pass improves no distances
            if (changes.empty())
                return result;
        }

        // scan for one more possible improvement to detect a reachable negative cycle
        for (const typename Graph<T>::Edge &edge : graph.edges())
        {
            const std::optional<long> &from = result.distances.at(edge.from);
            const std::optional<long> &to = result.distances.at(edge.to);

            // check whether this reachable edge still offers a cheaper route to its destination
            if (from && to && *from + edge.weight < *to)
            {
                // record the first such improvement and stop searching
                result.extraRelaxation = Relaxation<T>{edge, to, *from + edge.weight};
                break;
            }
        }
        return result;
    }
}
