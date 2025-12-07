#include "GraphDP.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <limits>

GraphDP::GraphDP() : numNodes(0) {}

GraphDP::~GraphDP() {}

void GraphDP::addEdge(int u, int v) {
    adjacencyList[u].push_back(v);
    adjacencyList[v].push_back(u); // Undirected graph
    
    numNodes = std::max(numNodes, std::max(u, v) + 1);
}

void GraphDP::addLabel(int node, const std::string& label) {
    nodeLabels[node] = label;
}

void GraphDP::addInfluenceScore(int node, int score) {
    influenceScores[node] = score;
}

const std::vector<int>& GraphDP::getNeighbors(int node) const {
    static const std::vector<int> empty;
    auto it = adjacencyList.find(node);
    if (it != adjacencyList.end()) {
        return it->second;
    }
    return empty;
}

std::string GraphDP::getNodeLabel(int node) const {
    auto it = nodeLabels.find(node);
    if (it != nodeLabels.end()) {
        return it->second;
    }
    return "User_" + std::to_string(node);
}

int GraphDP::getInfluenceScore(int node) const {
    auto it = influenceScores.find(node);
    if (it != influenceScores.end()) {
        return it->second;
    }
    return std::numeric_limits<int>::min(); // Indicate no score
}

int GraphDP::getNumNodes() const {
    return numNodes;
}

bool GraphDP::hasInfluenceScore(int node) const {
    return influenceScores.find(node) != influenceScores.end();
}

bool GraphDP::hasLabel(int node) const {
    return nodeLabels.find(node) != nodeLabels.end();
}

const std::unordered_map<int, int>& GraphDP::getInfluenceScores() const {
    return influenceScores;
}

const std::unordered_map<int, std::string>& GraphDP::getLabels() const {
    return nodeLabels;
}

const std::unordered_map<int, std::vector<int>>& GraphDP::getAdjacencyList() const {
    return adjacencyList;
}

GraphDP GraphDP::loadGraphFromFile(const std::string& filename) {
    GraphDP graph;
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        std::string altPaths[] = {
            filename,
            "../" + filename,
            "../data/" + filename,
            "../../data/" + filename,
            "data/" + filename
        };
        
        for (const auto& path : altPaths) {
            file.open(path);
            if (file.is_open()) {
                std::cout << "Found graph file at: " << path << std::endl;
                break;
            }
        }
        
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open graph file: " + filename);
        }
    }
    
    std::string line;
    int lineCount = 0;
    
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        int u, v;
        double weight; // We'll read but ignore weight
        
        if (!(iss >> u >> v >> weight)) {
            std::cerr << "Warning: Invalid line format at line " << lineCount << ": " << line << std::endl;
            continue;
        }
        
        graph.addEdge(u, v);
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

void GraphDP::loadLabelsFromFile(const std::string& filename) {
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        std::string altPaths[] = {
            filename,
            "../" + filename,
            "../data/" + filename,
            "../../data/" + filename,
            "data/" + filename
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

void GraphDP::loadInfluencesFromFile(const std::string& filename) {
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        std::string altPaths[] = {
            filename,
            "../" + filename,
            "../data/" + filename,
            "../../data/" + filename,
            "data/" + filename
        };
        
        for (const auto& path : altPaths) {
            file.open(path);
            if (file.is_open()) {
                std::cout << "Found influences file at: " << path << std::endl;
                break;
            }
        }
        
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open influences file: " + filename);
        }
    }
    
    std::string line;
    int lineCount = 0;
    
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        int nodeId, score;
        
        if (iss >> nodeId >> score) {
            addInfluenceScore(nodeId, score);
            lineCount++;
        } else {
            std::cerr << "Warning: Invalid line format at line " << lineCount << ": " << line << std::endl;
        }
        
        if (lineCount % 10000 == 0) {
            std::cout << "Loaded " << lineCount << " influence scores..." << std::endl;
        }
    }
    
    std::cout << "Influence scores loaded successfully! (" << lineCount << " scores)" << std::endl;
    file.close();
}

void GraphDP::printGraphInfo(int limit) const {
    std::cout << "\nGraph Information:" << std::endl;
    std::cout << "Total nodes: " << numNodes << std::endl;
    std::cout << "Nodes with labels: " << nodeLabels.size() << std::endl;
    std::cout << "Nodes with influence scores: " << influenceScores.size() << std::endl;
    std::cout << "Total edges: " << countEdges() << std::endl;
}

void GraphDP::printInfluences(int limit) const {
    std::cout << "\nFirst " << limit << " Influence Scores:" << std::endl;
    std::cout << std::string(40, '-') << std::endl;
    
    int count = 0;
    for (const auto& pair : influenceScores) {
        std::cout << "  " << getNodeLabel(pair.first) << " [" << pair.first 
                 << "]: " << pair.second << std::endl;
        count++;
        if (count >= limit) break;
    }
    
    if (influenceScores.size() > limit) {
        std::cout << "... and " << (influenceScores.size() - limit) << " more" << std::endl;
    }
}

void GraphDP::printLabels(int limit) const {
    std::cout << "\nFirst " << limit << " Labels:" << std::endl;
    std::cout << std::string(40, '-') << std::endl;
    
    int count = 0;
    for (const auto& pair : nodeLabels) {
        std::cout << "  " << pair.first << " -> " << pair.second << std::endl;
        count++;
        if (count >= limit) break;
    }
    
    if (nodeLabels.size() > limit) {
        std::cout << "... and " << (nodeLabels.size() - limit) << " more" << std::endl;
    }
}

int GraphDP::countNodesWithInfluence() const {
    return influenceScores.size();
}

int GraphDP::countEdges() const {
    int totalEdges = 0;
    for (const auto& pair : adjacencyList) {
        totalEdges += pair.second.size();
    }
    return totalEdges / 2; // Divide by 2 for undirected graph
}