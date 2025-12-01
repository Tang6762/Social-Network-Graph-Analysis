#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>
#include <unordered_map>
#include <string>
#include <utility>

class Graph {
private:
    int numNodes;
    std::unordered_map<int, std::vector<std::pair<int, double>>> adjacencyList;
    std::unordered_map<int, std::string> nodeLabels;
    
public:
    Graph();
    ~Graph();
    
    void addEdge(int u, int v, double weight);
    void addLabel(int node, const std::string& label);
    const std::vector<std::pair<int, double>>& getNeighbors(int node) const;
    std::string getNodeLabel(int node) const;
    bool hasLabel(int node) const;
    int getNumNodes() const;
    const std::unordered_map<int, std::vector<std::pair<int, double>>>& getAdjacencyList() const;
    const std::unordered_map<int, std::string>& getLabels() const;
    
    static Graph loadFromFile(const std::string& filename);
    void loadLabelsFromFile(const std::string& filename);
    void printGraph(int limit = 10) const;
    void printLabels(int limit = 10) const;
};

#endif // GRAPH_HPP