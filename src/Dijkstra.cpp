#include "Dijkstra.hpp"
#include <queue>
#include <vector>
#include <limits>
#include <iostream>
#include <algorithm>
#include <cmath>

Dijkstra::Dijkstra(const Graph& g) : graph(g) {}

std::pair<std::vector<double>, std::vector<int>> Dijkstra::shortestPath(int source) const {
    int n = graph.getNumNodes();
    std::vector<double> dist(n, std::numeric_limits<double>::infinity());
    std::vector<int> prev(n, -1);
    std::vector<bool> visited(n, false);
    
    // Min-heap priority queue: (distance, node)
    std::priority_queue<std::pair<double, int>,
                        std::vector<std::pair<double, int>>,
                        std::greater<std::pair<double, int>>> pq;
    
    dist[source] = 0;
    pq.push(std::make_pair(0.0, source));
    
    while (!pq.empty()) {
        std::pair<double, int> current = pq.top();
        pq.pop();
        
        double currentDist = current.first;
        int u = current.second;
        
        if (visited[u]) continue;
        visited[u] = true;
        
        for (const auto& neighbor : graph.getNeighbors(u)) {
            int v = neighbor.first;
            double weight = neighbor.second;
            
            if (!visited[v] && currentDist + weight < dist[v]) {
                dist[v] = currentDist + weight;
                prev[v] = u;
                pq.push(std::make_pair(dist[v], v));
            }
        }
    }
    
    return std::make_pair(dist, prev);
}

std::vector<int> Dijkstra::getPath(int source, int target, const std::vector<int>& predecessors) const {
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

void Dijkstra::printDistances(int source, int limit) const {
    std::pair<std::vector<double>, std::vector<int>> result = shortestPath(source);
    std::vector<double> distances = result.first;
    
    std::cout << "Distances from node " << source << ":\n";
    int count = 0;
    for (int i = 0; i < distances.size(); i++) {
        if (distances[i] < std::numeric_limits<double>::infinity()) {
            std::cout << "To node " << i << ": " << distances[i] << std::endl;
            count++;
            if (count >= limit) {
                std::cout << "... (showing first " << limit << " reachable nodes)" << std::endl;
                break;
            }
        }
    }
}