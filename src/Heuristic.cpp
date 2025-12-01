#include "Heuristic.hpp"
#include <iostream>

Heuristic::Heuristic(const Graph& graph) {
    const auto& adjList = graph.getAdjacencyList();
    for (const auto& pair : adjList) {
        neighborCount[pair.first] = pair.second.size();
    }
}

int Heuristic::getHeuristic(int node) const {
    auto it = neighborCount.find(node);
    if (it != neighborCount.end()) {
        return it->second;
    }
    return 0; // Node not found
}

void Heuristic::printHeuristics(int limit) const {
    int count = 0;
    for (const auto& pair : neighborCount) {
        std::cout << "h(" << pair.first << ") = " << pair.second << std::endl;
        count++;
        if (count >= limit) {
            std::cout << "... (showing first " << limit << " nodes)" << std::endl;
            break;
        }
    }
}