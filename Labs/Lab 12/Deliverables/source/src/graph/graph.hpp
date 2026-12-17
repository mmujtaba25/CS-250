#pragma once

#include <cstddef>
#include <expected>
#include <optional>
#include <functional>
#include <queue>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

enum class GraphType
{
    Undirected,
    Directed
};

template <typename T>
class Graph
{
public:
    using VertexList = std::vector<T>;
    using Components = std::vector<VertexList>;

private:
    struct Vertex
    {
        VertexList neighbors;
        std::size_t incoming = 0;
    };
    
    using AdjacencyList = std::unordered_map<T, Vertex>;
    using VertexIterator = typename AdjacencyList::const_iterator;

    GraphType type;
    AdjacencyList adjacency;
    VertexList labels;
    std::size_t edges = 0;

    VertexList traverse(const T &start, std::unordered_set<T> &visited) const
    {
        std::queue<T> pending;
        VertexList order;
        pending.push(start);
        visited.insert(start);

        while (!pending.empty())
        {
            T current = pending.front();
            pending.pop();
            order.push_back(current);

            for (const T &next : adjacency.find(current)->second.neighbors)
            {
                if (visited.insert(next).second)
                    pending.push(next);
            }
        }
        return order;
    }

public:
    explicit Graph(GraphType type = GraphType::Undirected) : type(type) {}

    bool addVertex(const T &value)
    {
        if (!adjacency.try_emplace(value).second)
            return false;

        labels.push_back(value);
        return true;
    }

    void addEdge(T from, T to)
    {
        // Missing endpoints are created automatically. An undirected loop counts twice
        // towards the degree but only once towards the edge count.
        addVertex(from);
        addVertex(to);
        Vertex &source = adjacency.find(from)->second;
        Vertex &target = adjacency.find(to)->second;
        source.neighbors.push_back(to);
        ++target.incoming;

        if (type == GraphType::Undirected)
        {
            target.neighbors.push_back(from);
            ++source.incoming;
        }
        ++edges;
    }

    std::size_t vertexCount() const { return labels.size(); }
    std::size_t edgeCount() const { return edges; }
    const VertexList &vertices() const { return labels; }

    std::optional<std::reference_wrapper<const VertexList>> neighbors(const T &v) const
    {
        const VertexIterator it = adjacency.find(v);
        if (it == adjacency.end())
            return std::nullopt;
        return std::cref(it->second.neighbors);
    }

    std::optional<std::size_t> inDegree(const T &v) const
    {
        const VertexIterator it = adjacency.find(v);
        if (it == adjacency.end())
            return std::nullopt;
        return it->second.incoming;
    }

    std::optional<std::size_t> outDegree(const T &v) const
    {
        const VertexIterator it = adjacency.find(v);
        if (it == adjacency.end())
            return std::nullopt;
        return it->second.neighbors.size();
    }

    std::optional<VertexList> breadth_first_search(const T &start) const
    {
        if (!adjacency.contains(start))
            return std::nullopt;
        std::unordered_set<T> visited;
        return traverse(start, visited);
    }

    std::expected<VertexList, std::string_view> topologicalSort() const
    {
        if (type != GraphType::Directed)
            return std::unexpected("Topological sorting requires a directed graph");

        std::unordered_map<T, std::size_t> remaining;
        std::queue<T> ready;
        for (const T &v : labels)
        {
            remaining[v] = *inDegree(v);
            if (remaining[v] == 0)
                ready.push(v);
        }

        VertexList order;
        while (!ready.empty())
        {
            T current = ready.front();
            ready.pop();
            order.push_back(current);
            for (const T &next : adjacency.find(current)->second.neighbors)
            {
                std::size_t &degree = remaining[next];
                --degree;
                if (degree == 0)
                    ready.push(next);
            }
        }

        if (order.size() != vertexCount())
            return std::unexpected("The graph contains a cycle. Topological sort is not possible.");
        return order;
    }

    std::optional<Components> connectedComponents() const
    {
        if (type != GraphType::Undirected)
            return std::nullopt;

        Components components;
        std::unordered_set<T> visited;
        for (const T &v : labels)
        {
            if (visited.find(v) == visited.end())
                components.push_back(traverse(v, visited));
        }
        return components;
    }

    std::optional<bool> isConnected() const
    {
        if (type != GraphType::Undirected)
            return std::nullopt;

        return !labels.empty() && breadth_first_search(labels.front())->size() == vertexCount();
    }
};
