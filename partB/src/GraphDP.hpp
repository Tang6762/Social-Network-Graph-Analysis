#ifndef GRAPH_DP_HPP
#define GRAPH_DP_HPP

#include <vector>
#include <unordered_map>
#include <string>
#include <utility>
#include <functional>

class GraphDP {
private:
    int numNodes;
    std::unordered_map<int, std::vector<int>> adjacencyList; // No weights needed for DP
    std::unordered_map<int, std::string> nodeLabels;
    std::unordered_map<int, int> influenceScores;
    
public:
    GraphDP();
    ~GraphDP();
    
    void addEdge(int u, int v);
    void addLabel(int node, const std::string& label);
    void addInfluenceScore(int node, int score);
    
    const std::vector<int>& getNeighbors(int node) const;
    std::string getNodeLabel(int node) const;
    int getInfluenceScore(int node) const;
    int getNumNodes() const;
    
    bool hasInfluenceScore(int node) const;
    bool hasLabel(int node) const;
    
    // Static methods to load from files
    static GraphDP loadGraphFromFile(const std::string& filename);
    void loadLabelsFromFile(const std::string& filename);
    void loadInfluencesFromFile(const std::string& filename);
    
    // Utility methods
    void printGraphInfo(int limit = 10) const;
    void printInfluences(int limit = 10) const;
    void printLabels(int limit = 10) const;
    
    // Getter methods
    const std::unordered_map<int, int>& getInfluenceScores() const;
    const std::unordered_map<int, std::string>& getLabels() const;
    const std::unordered_map<int, std::vector<int>>& getAdjacencyList() const;
    
    // Debug methods
    int countNodesWithInfluence() const;
    int countEdges() const;
};

#endif // GRAPH_DP_HPP