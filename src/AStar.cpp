#include "AStar.hpp"
#include <queue>
#include <vector>
#include <limits>
#include <iostream>
#include <algorithm>
#include <chrono>
#include <cmath>

AStar::AStar(const Graph& g, const Heuristic& h) : graph(g), heuristic(h) {}

std::pair<std::vector<double>, std::vector<int>> AStar::shortestPath(int source, int target) const {
    int n = graph.getNumNodes();
    std::vector<double> gScore(n, std::numeric_limits<double>::infinity());
    std::vector<double> fScore(n, std::numeric_limits<double>::infinity());
    std::vector<int> cameFrom(n, -1);
    
    // Min-heap priority queue: (fScore, node)
    std::priority_queue<std::pair<double, int>,
                        std::vector<std::pair<double, int>>,
                        std::greater<std::pair<double, int>>> openSet;
    
    gScore[source] = 0;
    fScore[source] = heuristic.getHeuristic(source);
    openSet.push(std::make_pair(fScore[source], source));
    
    while (!openSet.empty()) {
        std::pair<double, int> currentPair = openSet.top();
        openSet.pop();
        
        double currentFScore = currentPair.first;
        int current = currentPair.second;
        
        if (current == target) {
            break; // Found the target
        }
        
        // If the fScore in the queue is outdated, skip
        if (currentFScore > fScore[current]) {
            continue;
        }
        
        for (const auto& neighbor : graph.getNeighbors(current)) {
            int neighborNode = neighbor.first;
            double edgeWeight = neighbor.second;
            
            double tentativeGScore = gScore[current] + edgeWeight;
            
            if (tentativeGScore < gScore[neighborNode]) {
                cameFrom[neighborNode] = current;
                gScore[neighborNode] = tentativeGScore;
                fScore[neighborNode] = gScore[neighborNode] + heuristic.getHeuristic(neighborNode);
                openSet.push(std::make_pair(fScore[neighborNode], neighborNode));
            }
        }
    }
    
    return std::make_pair(gScore, cameFrom);
}

std::vector<int> AStar::getPath(int source, int target, const std::vector<int>& predecessors) const {
    std::vector<int> path;
    
    if (predecessors[target] == -1 && source != target) {
        return path; // No path exists
    }
    
    for (int v = target; v != -1; v = predecessors[v]) {
        path.push_back(v);
        if (v == source) break;
    }
    
    std::reverse(path.begin(), path.end());
    return path;
}

double AStar::runAndMeasureTime(int source, int target) const {
    auto start = std::chrono::high_resolution_clock::now();
    shortestPath(source, target);
    auto end = std::chrono::high_resolution_clock::now();
    
    std::chrono::duration<double> duration = end - start;
    return duration.count();
}