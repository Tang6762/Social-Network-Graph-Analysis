#include "utils.hpp"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <functional>
#include <cmath>

void utils::printPath(const std::vector<int>& path, const Graph& graph) {
    if (path.empty()) {
        std::cout << "No path exists!" << std::endl;
        return;
    }
    
    std::cout << "Path (IDs): ";
    for (size_t i = 0; i < path.size(); i++) {
        std::cout << path[i];
        if (i < path.size() - 1) {
            std::cout << " -> ";
        }
    }
    std::cout << std::endl;
}

void utils::printPathWithLabels(const std::vector<int>& path, const Graph& graph) {
    if (path.empty()) {
        std::cout << "No path exists!" << std::endl;
        return;
    }
    
    std::cout << "Path (Names): ";
    for (size_t i = 0; i < path.size(); i++) {
        std::cout << graph.getNodeLabel(path[i]);
        if (i < path.size() - 1) {
            std::cout << " -> ";
        }
    }
    std::cout << std::endl;
    
    std::cout << "Path (IDs): ";
    for (size_t i = 0; i < path.size(); i++) {
        std::cout << path[i];
        if (i < path.size() - 1) {
            std::cout << " -> ";
        }
    }
    std::cout << std::endl;
}

double utils::measureTime(std::function<void()> func) {
    auto start = std::chrono::high_resolution_clock::now();
    func();
    auto end = std::chrono::high_resolution_clock::now();
    
    std::chrono::duration<double> duration = end - start;
    return duration.count();
}

std::string utils::formatTime(double seconds) {
    if (seconds < 0.001) {
        return std::to_string(seconds * 1000000) + " µs";
    } else if (seconds < 1.0) {
        return std::to_string(seconds * 1000) + " ms";
    } else {
        return std::to_string(seconds) + " s";
    }
}

void utils::saveResultsToFile(const std::string& filename, 
                             double dijkstraTime, 
                             double astarTime, 
                             const std::vector<int>& dijkstraPath,
                             const std::vector<int>& astarPath,
                             double dijkstraDist,
                             double astarDist,
                             const Graph& graph) {
    // Always save in current directory, ignore any path in filename
    std::string simpleName = filename;
    size_t pos = filename.find_last_of("\\/");
    if (pos != std::string::npos) {
        simpleName = filename.substr(pos + 1);
    }
    
    std::ofstream file(simpleName);
    
    if (!file.is_open()) {
        std::cerr << "Error: Cannot create file " << simpleName << " in current directory!" << std::endl;
        return;
    }
    
    file << "===== Algorithm Comparison Results =====\n\n";
    file << "Dijkstra Algorithm:\n";
    file << "  Execution Time: " << formatTime(dijkstraTime) << "\n";
    file << "  Shortest Distance: " << dijkstraDist << "\n";
    file << "  Path Length: " << dijkstraPath.size() << " nodes\n";
    
    file << "  Path (Names): ";
    for (size_t i = 0; i < dijkstraPath.size(); i++) {
        file << graph.getNodeLabel(dijkstraPath[i]);
        if (i < dijkstraPath.size() - 1) file << " -> ";
    }
    file << "\n";
    
    file << "  Path (IDs): ";
    for (size_t i = 0; i < dijkstraPath.size(); i++) {
        file << dijkstraPath[i];
        if (i < dijkstraPath.size() - 1) file << " -> ";
    }
    file << "\n\n";
    
    file << "A* Algorithm:\n";
    file << "  Execution Time: " << formatTime(astarTime) << "\n";
    file << "  Shortest Distance: " << astarDist << "\n";
    file << "  Path Length: " << astarPath.size() << " nodes\n";
    
    file << "  Path (Names): ";
    for (size_t i = 0; i < astarPath.size(); i++) {
        file << graph.getNodeLabel(astarPath[i]);
        if (i < astarPath.size() - 1) file << " -> ";
    }
    file << "\n";
    
    file << "  Path (IDs): ";
    for (size_t i = 0; i < astarPath.size(); i++) {
        file << astarPath[i];
        if (i < astarPath.size() - 1) file << " -> ";
    }
    file << "\n\n";
    
    file << "Comparison:\n";
    double timeDiff = dijkstraTime - astarTime;
    file << "  Time Difference: " << formatTime(std::fabs(timeDiff)) << "\n";
    if (dijkstraTime > 0) {
        double speedup = (dijkstraTime - astarTime) / dijkstraTime * 100;
        file << "  A* is " << std::fabs(speedup) << "% " 
             << (speedup > 0 ? "faster" : "slower") << " than Dijkstra\n";
    }
    
    file << "\n========================================\n";
    file << "Graph Statistics:\n";
    file << "  Total Nodes: " << graph.getNumNodes() << "\n";
    file << "  Nodes with Labels: " << graph.getLabels().size() << "\n";
    file << "  Source: " << graph.getNodeLabel(0) << " [0]\n";
    file << "  Target: " << graph.getNodeLabel(1000) << " [1000]\n";
    file << "========================================\n";
    
    file.close();
    std::cout << "Results saved to " << simpleName << std::endl;
}