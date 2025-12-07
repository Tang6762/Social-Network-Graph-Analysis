#include "InfluenceAnalyzer.hpp"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <functional>
#include <stack>
#include <queue>
#include <cmath>

InfluenceAnalyzer::InfluenceAnalyzer(const GraphDP& g) : graph(g) {
    int n = graph.getNumNodes();
    dp.resize(n, -1);
    nextNode.resize(n, -1);
    visited.resize(n, false);
    inStack.resize(n, false);
}

int InfluenceAnalyzer::dfs(int node) {
    // If already computed, return memoized value
    if (dp[node] != -1) {
        return dp[node];
    }
    
    // Mark as visiting for cycle detection
    if (inStack[node]) {
        // Detected a cycle - shouldn't happen in strictly increasing influence paths
        return 1;
    }
    inStack[node] = true;
    
    int currentInfluence = graph.getInfluenceScore(node);
    int maxLength = 1; // At least the node itself
    int bestNext = -1;
    
    // Explore all neighbors
    for (int neighbor : graph.getNeighbors(node)) {
        int neighborInfluence = graph.getInfluenceScore(neighbor);
        
        // Check if influence is strictly increasing
        if (neighborInfluence > currentInfluence) {
            int neighborLength = dfs(neighbor);
            if (neighborLength + 1 > maxLength) {
                maxLength = neighborLength + 1;
                bestNext = neighbor;
            }
        }
    }
    
    // Memoize results
    dp[node] = maxLength;
    nextNode[node] = bestNext;
    
    // Mark as not in stack
    inStack[node] = false;
    visited[node] = true;
    
    return maxLength;
}

bool InfluenceAnalyzer::hasCycle(int node) {
    std::vector<bool> localVisited(graph.getNumNodes(), false);
    std::vector<bool> localStack(graph.getNumNodes(), false);
    
    std::function<bool(int)> dfsCycle = [&](int current) -> bool {
        if (localStack[current]) return true;
        if (localVisited[current]) return false;
        
        localVisited[current] = true;
        localStack[current] = true;
        
        for (int neighbor : graph.getNeighbors(current)) {
            if (graph.getInfluenceScore(neighbor) > graph.getInfluenceScore(current)) {
                if (dfsCycle(neighbor)) {
                    return true;
                }
            }
        }
        
        localStack[current] = false;
        return false;
    };
    
    return dfsCycle(node);
}

std::pair<int, std::vector<int>> InfluenceAnalyzer::findLongestIncreasingInfluencePath() {
    int n = graph.getNumNodes();
    int maxLength = 0;
    int startNode = -1;
    
    // Reset DP table (in case of multiple runs)
    std::fill(dp.begin(), dp.end(), -1);
    std::fill(nextNode.begin(), nextNode.end(), -1);
    std::fill(visited.begin(), visited.end(), false);
    std::fill(inStack.begin(), inStack.end(), false);
    
    // Run DFS from all nodes
    for (int i = 0; i < n; i++) {
        // Only consider nodes with influence scores
        if (graph.hasInfluenceScore(i)) {
            int length = dfs(i);
            if (length > maxLength) {
                maxLength = length;
                startNode = i;
            }
        }
    }
    
    // Reconstruct the path
    std::vector<int> path;
    if (startNode != -1) {
        int current = startNode;
        while (current != -1) {
            path.push_back(current);
            current = nextNode[current];
        }
    }
    
    return {maxLength, path};
}

std::pair<int, std::vector<int>> InfluenceAnalyzer::findLongestPathFromNode(int startNode) {
    // Reset DP for this node and its reachable nodes
    int n = graph.getNumNodes();
    
    // Use iterative approach instead of recursive to avoid stack overflow
    std::vector<bool> toReset(n, false);
    std::queue<int> nodesToReset;
    
    if (dp[startNode] != -1) {
        nodesToReset.push(startNode);
        toReset[startNode] = true;
    }
    
    while (!nodesToReset.empty()) {
        int node = nodesToReset.front();
        nodesToReset.pop();
        
        dp[node] = -1;
        nextNode[node] = -1;
        visited[node] = false;
        inStack[node] = false;
        
        for (int neighbor : graph.getNeighbors(node)) {
            if (dp[neighbor] != -1 && !toReset[neighbor]) {
                nodesToReset.push(neighbor);
                toReset[neighbor] = true;
            }
        }
    }
    
    // Run DFS from start node
    int length = dfs(startNode);
    
    // Reconstruct path
    std::vector<int> path;
    int current = startNode;
    while (current != -1) {
        path.push_back(current);
        current = nextNode[current];
    }
    
    return {length, path};
}

std::vector<int> InfluenceAnalyzer::findPossibleStartNodes() {
    std::vector<int> startNodes;
    int n = graph.getNumNodes();
    
    for (int i = 0; i < n; i++) {
        if (graph.hasInfluenceScore(i)) {
            bool hasSmallerNeighbor = false;
            int currentInfluence = graph.getInfluenceScore(i);
            
            for (int neighbor : graph.getNeighbors(i)) {
                if (graph.hasInfluenceScore(neighbor) && 
                    graph.getInfluenceScore(neighbor) < currentInfluence) {
                    hasSmallerNeighbor = true;
                    break;
                }
            }
            
            // If no neighbor has smaller influence, this could be a start node
            if (!hasSmallerNeighbor) {
                startNodes.push_back(i);
            }
        }
    }
    
    return startNodes;
}

std::pair<double, std::pair<int, std::vector<int>>> InfluenceAnalyzer::runAndMeasure() {
    auto start = std::chrono::high_resolution_clock::now();
    auto result = findLongestIncreasingInfluencePath();
    auto end = std::chrono::high_resolution_clock::now();
    
    std::chrono::duration<double> duration = end - start;
    return {duration.count(), result};
}

void InfluenceAnalyzer::printDPTable(int limit) const {
    std::cout << "\nDP Table (first " << limit << " nodes):" << std::endl;
    std::cout << std::string(50, '-') << std::endl;
    std::cout << "Node\tLabel\tInfluence\tDP Length\tNext Node" << std::endl;
    std::cout << std::string(50, '-') << std::endl;
    
    int count = 0;
    int n = graph.getNumNodes();
    for (int i = 0; i < n && count < limit; i++) {
        if (graph.hasInfluenceScore(i)) {
            std::cout << i << "\t" 
                     << graph.getNodeLabel(i).substr(0, 10) << "...\t"
                     << graph.getInfluenceScore(i) << "\t\t"
                     << (dp[i] != -1 ? std::to_string(dp[i]) : "-") << "\t\t"
                     << (nextNode[i] != -1 ? std::to_string(nextNode[i]) : "-")
                     << std::endl;
            count++;
        }
    }
    
    if (count == 0) {
        std::cout << "No nodes with influence scores in first " << limit << " nodes." << std::endl;
    }
}

std::string InfluenceAnalyzer::getPathString(const std::vector<int>& path) const {
    if (path.empty()) {
        return "Empty path";
    }
    
    std::string result;
    for (size_t i = 0; i < path.size(); i++) {
        int node = path[i];
        result += graph.getNodeLabel(node) + " [" + std::to_string(node) 
                 + ", Influence: " + std::to_string(graph.getInfluenceScore(node)) + "]";
        
        if (i < path.size() - 1) {
            result += " -> ";
        }
    }
    
    return result;
}

void InfluenceAnalyzer::saveResultsToFile(const std::string& filename, 
                                         const std::vector<int>& path, 
                                         int length, 
                                         double timeTaken) const {
    std::ofstream file(filename);
    
    if (!file.is_open()) {
        std::cerr << "Error: Cannot create file " << filename << std::endl;
        return;
    }
    
    file << "===== Longest Increasing Influence Path Results =====\n\n";
    file << "Algorithm: Dynamic Programming (Memoized DFS)\n";
    file << "Execution Time: " << timeTaken << " seconds\n";
    file << "Maximum Path Length: " << length << " nodes\n";
    file << "Total Nodes in Graph: " << graph.getNumNodes() << "\n";
    file << "Nodes with Influence Scores: " << graph.countNodesWithInfluence() << "\n\n";
    
    file << "Optimal Path:\n";
    file << std::string(60, '-') << "\n";
    
    if (path.empty()) {
        file << "No valid increasing influence path found.\n";
    } else {
        for (size_t i = 0; i < path.size(); i++) {
            int node = path[i];
            file << i + 1 << ". " << graph.getNodeLabel(node) 
                 << " [ID: " << node 
                 << ", Influence: " << graph.getInfluenceScore(node) << "]\n";
            
            if (i < path.size() - 1) {
                int nextNode = path[i + 1];
                int diff = graph.getInfluenceScore(nextNode) - graph.getInfluenceScore(node);
                file << "    ↑ Influence increases by " << diff << "\n";
            }
        }
    }
    
    file << "\n" << std::string(60, '-') << "\n";
    file << "Path Statistics:\n";
    file << "  Total influence gain: " 
         << (path.empty() ? 0 : graph.getInfluenceScore(path.back()) - graph.getInfluenceScore(path.front()))
         << " points\n";
    
    if (path.size() > 1) {
        file << "  Average influence gain per step: "
             << (graph.getInfluenceScore(path.back()) - graph.getInfluenceScore(path.front())) / (path.size() - 1.0)
             << " points\n";
    }
    
    file << "\n========================================\n";
    file << "Graph Information:\n";
    file << "  Total nodes: " << graph.getNumNodes() << "\n";
    file << "  Nodes with labels: " << graph.getLabels().size() << "\n";
    file << "  Nodes with influence scores: " << graph.countNodesWithInfluence() << "\n";
    file << "  Total edges: " << graph.countEdges() << "\n";
    file << "========================================\n";
    
    file.close();
    std::cout << "Results saved to " << filename << std::endl;
}