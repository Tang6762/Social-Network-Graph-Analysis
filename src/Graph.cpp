#include "Graph.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>

Graph::Graph() : numNodes(0) {}

Graph::~Graph() {}

void Graph::addEdge(int u, int v, double weight) {
    adjacencyList[u].emplace_back(v, weight);
    adjacencyList[v].emplace_back(u, weight); // Undirected graph
    
    // Update node count
    numNodes = std::max(numNodes, std::max(u, v) + 1);
}

void Graph::addLabel(int node, const std::string& label) {
    nodeLabels[node] = label;
}

const std::vector<std::pair<int, double>>& Graph::getNeighbors(int node) const {
    static const std::vector<std::pair<int, double>> empty;
    auto it = adjacencyList.find(node);
    if (it != adjacencyList.end()) {
        return it->second;
    }
    return empty;
}

std::string Graph::getNodeLabel(int node) const {
    auto it = nodeLabels.find(node);
    if (it != nodeLabels.end()) {
        return it->second;
    }
    return "User_" + std::to_string(node);
}

bool Graph::hasLabel(int node) const {
    return nodeLabels.find(node) != nodeLabels.end();
}

int Graph::getNumNodes() const {
    return numNodes;
}

const std::unordered_map<int, std::vector<std::pair<int, double>>>& Graph::getAdjacencyList() const {
    return adjacencyList;
}

const std::unordered_map<int, std::string>& Graph::getLabels() const {
    return nodeLabels;
}

Graph Graph::loadFromFile(const std::string& filename) {
    Graph graph;
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        // Try alternative paths if the provided one doesn't work
        std::string altPaths[] = {
            filename,
            "../" + filename,
            "data/" + filename,
            "../data/" + filename,
            "../../data/" + filename
        };
        
        for (const auto& path : altPaths) {
            file.open(path);
            if (file.is_open()) {
                std::cout << "Found graph file at: " << path << std::endl;
                break;
            }
        }
        
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open graph file: " + filename + 
                                   "\nTried multiple paths. Make sure the file exists.");
        }
    }
    
    std::string line;
    int lineCount = 0;
    
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        int u, v;
        double weight;
        
        if (!(iss >> u >> v >> weight)) {
            std::cerr << "Warning: Invalid line format at line " << lineCount << ": " << line << std::endl;
            continue;
        }
        
        graph.addEdge(u, v, weight);
        lineCount++;
        
        if (lineCount % 100000 == 0) {
            std::cout << "Loaded " << lineCount << " edges..." << std::endl;
        }
    }
    
    std::cout << "Graph loaded successfully!" << std::endl;
    std::cout << "Total edges: " << lineCount << std::endl;
    std::cout << "Total nodes: " << graph.getNumNodes() << std::endl;
    
    file.close();
    return graph;
}

void Graph::loadLabelsFromFile(const std::string& filename) {
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        // Try alternative paths
        std::string altPaths[] = {
            filename,
            "../" + filename,
            "data/" + filename,
            "../data/" + filename,
            "../../data/" + filename
        };
        
        for (const auto& path : altPaths) {
            file.open(path);
            if (file.is_open()) {
                std::cout << "Found labels file at: " << path << std::endl;
                break;
            }
        }
        
        if (!file.is_open()) {
            std::cerr << "Warning: Cannot open labels file: " << filename << std::endl;
            std::cerr << "Continuing without labels..." << std::endl;
            return;
        }
    }
    
    std::string line;
    int lineCount = 0;
    
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        int nodeId;
        std::string label;
        
        if (iss >> nodeId) {
            // Get the rest of the line as the label
            std::getline(iss, label);
            
            // Trim leading whitespace
            size_t start = label.find_first_not_of(" \t");
            if (start != std::string::npos) {
                label = label.substr(start);
            }
            
            if (!label.empty()) {
                addLabel(nodeId, label);
                lineCount++;
            }
        }
        
        if (lineCount % 10000 == 0) {
            std::cout << "Loaded " << lineCount << " labels..." << std::endl;
        }
    }
    
    std::cout << "Labels loaded successfully! (" << lineCount << " labels)" << std::endl;
    file.close();
}

void Graph::printGraph(int limit) const {
    int count = 0;
    for (const auto& pair : adjacencyList) {
        std::cout << getNodeLabel(pair.first) << " [" << pair.first << "] connects to: ";
        for (const auto& neighbor : pair.second) {
            std::cout << getNodeLabel(neighbor.first) << " [" << neighbor.first << "], weight: " << neighbor.second << " | ";
        }
        std::cout << std::endl;
        count++;
        if (count >= limit) {
            std::cout << "... (showing first " << limit << " nodes)" << std::endl;
            break;
        }
    }
}

void Graph::printLabels(int limit) const {
    int count = 0;
    std::cout << "Node Labels:" << std::endl;
    for (const auto& pair : nodeLabels) {
        std::cout << "  " << pair.first << " -> " << pair.second << std::endl;
        count++;
        if (count >= limit) {
            std::cout << "... (showing first " << limit << " labels)" << std::endl;
            break;
        }
    }
}