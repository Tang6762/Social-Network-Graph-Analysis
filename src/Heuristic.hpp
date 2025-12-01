#ifndef HEURISTIC_HPP
#define HEURISTIC_HPP

#include "Graph.hpp"
#include <unordered_map>

class Heuristic {
private:
    std::unordered_map<int, int> neighborCount;
    
public:
    Heuristic(const Graph& graph);
    int getHeuristic(int node) const;
    void printHeuristics(int limit = 10) const;
};

#endif // HEURISTIC_HPP