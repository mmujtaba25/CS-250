#pragma once

#include <climits>
#include <cstdio>
#include <format>
#include <iostream>
#include <optional>
#include <print>
#include <sstream>
#include <string>
#include <string_view>
#include <unistd.h>

#include "graph.hpp"

inline bool readLine(std::istream &in, std::string_view prompt, std::string &line)
{
    // Echo example values through the same prompts used for keyboard input.
    if (&in != &std::cin)
    {
        if (!std::getline(in, line))
            return false;
        std::println("{} > {}", prompt, line);
        return true;
    }
    if (isatty(fileno(stdin)))
    {
        std::print("{} > ", prompt);
        std::fflush(stdout);
    }
    return static_cast<bool>(std::getline(in, line));
}

inline bool readNumber(std::istream &in, std::string_view prompt, int &value, int minimum, int maximum = INT_MAX)
{
    const bool interactive = &in != &std::cin || isatty(fileno(stdin));
    do
    {
        bool valid;
        if (interactive)
        {
            std::string line;
            if (!readLine(in, prompt, line))
                return false;
            std::istringstream input(line);
            valid = (input >> value) && (input >> std::ws).eof();
        }
        else
            valid = static_cast<bool>(in >> value);

        if (valid && value >= minimum && value <= maximum)
            return true;

        if (maximum == INT_MAX)
            std::println(stderr, "  Enter an integer of at least {}.", minimum);
        else
            std::println(stderr, "  Enter a vertex between 1 and {}.", maximum);
    } while (interactive);
    return false;
}

inline std::optional<Graph<int>> readGraph(std::istream &in)
{
    int vertices, edges;
    if (!readNumber(in, "Number of vertices", vertices, 1) ||
        !readNumber(in, "Number of edges   ", edges, 0))
        return std::nullopt;

    Graph<int> graph;
    for (int i = 0; i < vertices; ++i)
        graph.addVertex(i + 1);

    const bool interactive = &in != &std::cin || isatty(fileno(stdin));
    // Packed input uses triples. With one edge per line the weight is optional.
    bool packed = false;
    if (!interactive && edges > 0)
    {
        while (in.peek() == ' ' || in.peek() == '\t')
            in.get();
        packed = in.peek() != '\n' && in.peek() != '\r';
    }

    for (int i = 0; i < edges;)
    {
        int from, to, weight = 1;
        std::string error;
        if (packed)
        {
            if (!(in >> from >> to >> weight))
                error = "Expected three integers per edge.";
        }
        else
        {
            std::string line;
            if (!interactive)
                in >> std::ws;
            std::println();
            if (!readLine(in, std::format("Edge {}/{} [\033[4mfrom\033[24m \033[4mto\033[24m \033[4mweight\033[24m=1]", i + 1, edges), line))
                return std::nullopt;

            std::istringstream input(line);
            if (!(input >> from))
                error = "Expected a starting vertex.";
            else if ((input >> std::ws).eof())
                error = "Missing destination vertex.";
            else if (!(input >> to))
                error = "Expected an integer destination vertex.";
            else if (!(input >> std::ws).eof() && !(input >> weight))
                error = "Expected an integer weight.";
            else if (!(input >> std::ws).eof())
                error = "Expected two vertices and an optional weight.";
        }

        if (error.empty() && (!graph.hasVertex(from) || !graph.hasVertex(to)))
            error = std::format("Vertex {} does not exist. Expected 1–{}.",
                                graph.hasVertex(from) ? to : from, vertices);
        if (error.empty() && weight < 0)
            error = "Dijkstra requires nonnegative weights.";

        if (!error.empty())
        {
            std::println(stderr, "  {}", error);
            if (!interactive)
                return std::nullopt;
            continue;
        }

        graph.addEdge(from, to, weight);
        ++i;
    }
    return graph;
}
