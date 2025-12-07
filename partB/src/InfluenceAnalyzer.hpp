#ifndef INFLUENCE_ANALYZER_HPP
#define INFLUENCE_ANALYZER_HPP

#include "GraphDP.hpp"
#include <vector>
#include <utility>
#include <string>
#include <chrono>

class InfluenceAnalyzer {
private:
    const GraphDP& graph;
    std::vector<int> dp; // dp[i] = longest increasing path starting from node i
    std::vector<int> nextNode; // nextNode[i] = next node in optimal path from i
    std::vector<bool> visited;
    std::vector<bool> inStack; // For cycle detection
    
    // DFS with memoization
    int dfs(int node);
    
    // Check for cycles (shouldn't happen in increasing influence paths)
    bool hasCycle(int node);
    
public:
    InfluenceAnalyzer(const GraphDP& g);
    
    // Main algorithm
    std::pair<int, std::vector<int>> findLongestIncreasingInfluencePath();
    
    // Alternative: Find longest path from a specific start node
    std::pair<int, std::vector<int>> findLongestPathFromNode(int startNode);
    
    // Find all nodes that could start the longest path
    std::vector<int> findPossibleStartNodes();
    
    // Performance measurement
    std::pair<double, std::pair<int, std::vector<int>>> runAndMeasure();
    
    // Utility methods
    void printDPTable(int limit = 20) const;
    std::string getPathString(const std::vector<int>& path) const;
    void saveResultsToFile(const std::string& filename, 
                          const std::vector<int>& path, 
                          int length, 
                          double timeTaken) const;
};

#endif // INFLUENCE_ANALYZER_HPP