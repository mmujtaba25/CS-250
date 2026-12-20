#pragma once

#include <cstddef>
#include <unordered_set>
#include <vector>

template <typename T>
class Graph
{
public:
    struct Edge
    {
        T from;
        T to;
        int weight;
    };

private:
    std::unordered_set<T> vertexSet;
    std::vector<Edge> edgeList;

public:
    bool addVertex(const T &vertex)
    {
        return vertexSet.insert(vertex).second;
    }

    void addEdge(const T &from, const T &to, int weight)
    {
        addVertex(from);
        addVertex(to);
        edgeList.push_back({from, to, weight});
    }

    bool hasVertex(const T &vertex) const { return vertexSet.contains(vertex); }
    std::size_t vertexCount() const { return vertexSet.size(); }
    const std::unordered_set<T> &vertices() const { return vertexSet; }
    const std::vector<Edge> &edges() const { return edgeList; }
};
