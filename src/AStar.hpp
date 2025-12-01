#ifndef ASTAR_HPP
#define ASTAR_HPP

#include "Graph.hpp"
#include "Heuristic.hpp"
#include <vector>
#include <utility>

class AStar {
private:
    const Graph& graph;
    const Heuristic& heuristic;
    
public:
    AStar(const Graph& g, const Heuristic& h);
    std::pair<std::vector<double>, std::vector<int>> shortestPath(int source, int target) const;
    std::vector<int> getPath(int source, int target, const std::vector<int>& predecessors) const;
    double runAndMeasureTime(int source, int target) const;
};

#endif // ASTAR_HPP