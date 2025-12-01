#ifndef DIJKSTRA_HPP
#define DIJKSTRA_HPP

#include "Graph.hpp"
#include <vector>
#include <utility>

class Dijkstra {
private:
    const Graph& graph;
    
public:
    Dijkstra(const Graph& g);
    std::pair<std::vector<double>, std::vector<int>> shortestPath(int source) const;
    std::vector<int> getPath(int source, int target, const std::vector<int>& predecessors) const;
    void printDistances(int source, int limit = 10) const;
};

#endif // DIJKSTRA_HPP