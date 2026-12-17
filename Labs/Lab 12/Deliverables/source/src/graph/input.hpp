#pragma once

#include <cctype>
#include <cstdio>
#include <iostream>
#include <print>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <unistd.h>

#include "graph.hpp"

inline bool readIntegerPair(const std::string &line, int &first, int &second)
{
    std::istringstream input(line);
    if (!(input >> first) || !std::isspace(input.peek()) || !(input >> second))
        return false;

    input >> std::ws;
    return input.eof();
}

inline bool readGraph(Graph<int> &graph, bool directed)
{
    const bool interactive = isatty(fileno(stdin));
    const std::string_view edgeFormat = directed ? "from to" : "u v";
    std::string line;
    while (true)
    {
        int vertices, edges;
        if (interactive)
        {
            std::print("> Vertex and edge counts [V E]: ");
            std::fflush(stdout);
            if (!std::getline(std::cin, line))
                return false;
            if (!readIntegerPair(line, vertices, edges))
            {
                std::println(stderr, "! ALERT ! Please enter in format \"V E\"\n");
                continue;
            }
        }
        else if (!(std::cin >> vertices >> edges))
        {
            std::println(stderr, "! ALERT ! Please enter in format \"V E\"");
            return false;
        }

        if (vertices < 0 || edges < 0 || (vertices == 0 && edges > 0))
        {
            std::println(stderr, "! ALERT ! Counts must be nonnegative. Edges require at least one vertex.");
            if (!interactive)
                return false;
            std::println(stderr);
            continue;
        }

        Graph<int> candidate(directed ? GraphType::Directed : GraphType::Undirected);
        for (int vertex : std::views::iota(0, vertices))
            candidate.addVertex(vertex);

        if (interactive && edges > 0)
        {
            if (vertices == 1)
                std::println("\nOnly one edge is valid [0 0].");
            else
                std::println("\nUse vertex labels 0 to {}.", vertices - 1);
            std::println("Type \"restart\" to change the counts.\n");
        }

        int entered = 0;
        while (entered < edges)
        {
            int from, to;
            if (interactive)
            {
                std::print("> Edge {}/{} [{}]: ", entered + 1, edges, edgeFormat);
                std::fflush(stdout);
                if (!std::getline(std::cin, line))
                    return false;
                if (line == "restart")
                {
                    std::println();
                    break;
                }
                if (!readIntegerPair(line, from, to))
                {
                    std::println(stderr, "! ALERT ! Please enter in format \"{}\"\n", edgeFormat);
                    continue;
                }
            }
            else if (!(std::cin >> from >> to))
            {
                std::println(stderr, "! ALERT ! Please enter in format \"{}\"", edgeFormat);
                return false;
            }

            if (from < 0 || from >= vertices || to < 0 || to >= vertices)
            {
                if (vertices == 1)
                    std::println(stderr, "! ALERT ! Only vertex 0 exists. Enter \"0 0\" for a loop.");
                else
                    std::println(stderr, "! ALERT ! Both labels must be between 0 and {}.", vertices - 1);
                if (!interactive)
                    return false;
                std::println(stderr);
                continue;
            }

            candidate.addEdge(from, to);
            ++entered;
        }

        if (entered == edges)
        {
            graph = std::move(candidate);
            return true;
        }
    }
}
