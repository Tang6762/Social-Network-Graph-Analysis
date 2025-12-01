#include <iostream>
#include <chrono>
#include <random>
#include <cmath>
#include <limits>
#include <string>
#include <sstream>
#include "Graph.hpp"
#include "Dijkstra.hpp"
#include "Heuristic.hpp"
#include "AStar.hpp"
#include "utils.hpp"

// Function to get integer input with validation
int getIntegerInput(const std::string& prompt, int minValue = 0, int maxValue = 39999) {
    int value;
    std::string input;
    
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        
        std::stringstream ss(input);
        if (ss >> value && ss.eof()) {
            if (value >= minValue && value <= maxValue) {
                return value;
            } else {
                std::cout << "Please enter a value between " << minValue << " and " << maxValue << std::endl;
            }
        } else {
            std::cout << "Invalid input. Please enter a valid integer." << std::endl;
        }
    }
}

// Function to get yes/no input
bool getYesNoInput(const std::string& prompt) {
    std::string input;
    
    while (true) {
        std::cout << prompt << " (y/n): ";
        std::getline(std::cin, input);
        
        if (input == "y" || input == "Y" || input == "yes" || input == "YES") {
            return true;
        } else if (input == "n" || input == "N" || input == "no" || input == "NO") {
            return false;
        } else {
            std::cout << "Please enter 'y' for yes or 'n' for no." << std::endl;
        }
    }
}

int main() {
    std::cout << "========================================\n";
    std::cout << "Social Network Analysis - Part A (Enhanced)\n";
    std::cout << "========================================\n\n";
    
    try {
        // Step 1: Load graph from file
        std::cout << "Loading graph from file..." << std::endl;
        Graph graph = Graph::loadFromFile("social-network-proj-graph.txt");
        
        // Step 2: Load labels from file
        std::cout << "\nLoading user labels from file..." << std::endl;
        graph.loadLabelsFromFile("social-network-proj-LABELS.txt");
        
        int maxNode = graph.getNumNodes() - 1;
        
        // Step 3: Print graph info
        std::cout << "\n========================================\n";
        std::cout << "Graph Information\n";
        std::cout << "========================================\n";
        std::cout << "Number of nodes: " << graph.getNumNodes() << std::endl;
        std::cout << "Number of nodes with labels: " << graph.getLabels().size() << std::endl;
        std::cout << "Valid node range: 0 to " << maxNode << std::endl;
        
        // Display some sample nodes with labels
        std::cout << "\nSample nodes (first 10):\n";
        std::cout << "-------------------------\n";
        for (int i = 0; i < std::min(10, maxNode); i++) {
            std::cout << "  " << i << ": " << graph.getNodeLabel(i) << std::endl;
        }
        
        // Ask user if they want to see more nodes
        if (getYesNoInput("\nDo you want to see more nodes?")) {
            int start = getIntegerInput("Enter starting node ID: ", 0, maxNode);
            int count = getIntegerInput("How many nodes to display? (1-50): ", 1, 50);
            
            std::cout << "\nNodes " << start << " to " << std::min(start + count - 1, maxNode) << ":\n";
            std::cout << "-------------------------\n";
            for (int i = start; i < std::min(start + count, maxNode + 1); i++) {
                std::cout << "  " << i << ": " << graph.getNodeLabel(i) << std::endl;
            }
        }
        
        // Step 4: Get source and target nodes from user
        std::cout << "\n========================================\n";
        std::cout << "Select Source and Target Nodes\n";
        std::cout << "========================================\n";
        
        int source, target;
        
        // Get source node
        while (true) {
            source = getIntegerInput("Enter source node ID (0-" + std::to_string(maxNode) + "): ", 0, maxNode);
            
            // Check if source node has connections
            if (graph.getNeighbors(source).empty()) {
                std::cout << "Warning: Node " << source << " has no connections. Choose another node." << std::endl;
                if (!getYesNoInput("Do you want to continue with this node anyway?")) {
                    continue;
                }
            }
            break;
        }
        
        // Get target node
        while (true) {
            target = getIntegerInput("Enter target node ID (0-" + std::to_string(maxNode) + "): ", 0, maxNode);
            
            if (target == source) {
                std::cout << "Error: Target cannot be the same as source. Please choose a different node." << std::endl;
                continue;
            }
            
            // Check if target node has connections
            if (graph.getNeighbors(target).empty()) {
                std::cout << "Warning: Node " << target << " has no connections. Choose another node." << std::endl;
                if (!getYesNoInput("Do you want to continue with this node anyway?")) {
                    continue;
                }
            }
            break;
        }
        
        // Display selected nodes
        std::cout << "\nSelected Nodes:\n";
        std::cout << "  Source: " << graph.getNodeLabel(source) << " [" << source << "]\n";
        std::cout << "  Target: " << graph.getNodeLabel(target) << " [" << target << "]\n";
        
        // Step 5: Create heuristic
        std::cout << "\nCreating heuristic (number of neighbors)...\n";
        Heuristic heuristic(graph);
        
        // Display heuristic for selected nodes
        std::cout << "Heuristic values:\n";
        std::cout << "  h(" << source << ") = " << heuristic.getHeuristic(source) << " neighbors\n";
        std::cout << "  h(" << target << ") = " << heuristic.getHeuristic(target) << " neighbors\n";
        
        // Step 6: Initialize algorithms
        Dijkstra dijkstra(graph);
        AStar astar(graph, heuristic);
        
        std::cout << "\n========================================\n";
        std::cout << "Running Algorithms\n";
        std::cout << "Source: " << graph.getNodeLabel(source) << " [" << source << "]\n";
        std::cout << "Target: " << graph.getNodeLabel(target) << " [" << target << "]\n";
        std::cout << "========================================\n\n";
        
        // Ask user if they want to see algorithm details
        bool showDetails = getYesNoInput("Do you want to see detailed algorithm execution information?");
        
        // Step 7: Run Dijkstra
        std::cout << "\n" << std::string(50, '=') << "\n";
        std::cout << "Running Dijkstra Algorithm...\n";
        
        if (showDetails) {
            std::cout << "Finding shortest paths from " << graph.getNodeLabel(source) 
                     << " to ALL reachable nodes...\n";
        }
        
        auto dijkstraStart = std::chrono::high_resolution_clock::now();
        std::pair<std::vector<double>, std::vector<int>> dijkstraResult = dijkstra.shortestPath(source);
        auto dijkstraEnd = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> dijkstraDuration = dijkstraEnd - dijkstraStart;
        
        std::vector<double> dijkstraDistances = dijkstraResult.first;
        std::vector<int> dijkstraPredecessors = dijkstraResult.second;
        
        std::vector<int> dijkstraPath = dijkstra.getPath(source, target, dijkstraPredecessors);
        double dijkstraDist = dijkstraDistances[target];
        
        std::cout << "✓ Dijkstra completed in " << utils::formatTime(dijkstraDuration.count()) << "\n";
        if (!dijkstraPath.empty()) {
            std::cout << "Shortest distance: " << dijkstraDist << std::endl;
            std::cout << "Path found (" << dijkstraPath.size() << " nodes):\n";
            utils::printPathWithLabels(dijkstraPath, graph);
        } else {
            std::cout << "✗ No path found from " << graph.getNodeLabel(source) 
                     << " to " << graph.getNodeLabel(target) << std::endl;
        }
        
        // Step 8: Run A*
        std::cout << "\n" << std::string(50, '=') << "\n";
        std::cout << "Running A* Algorithm...\n";
        
        if (showDetails) {
            std::cout << "Using heuristic (neighbor count) to guide search toward target...\n";
            std::cout << "Heuristic values along path will guide the algorithm.\n";
        }
        
        auto astarStart = std::chrono::high_resolution_clock::now();
        std::pair<std::vector<double>, std::vector<int>> astarResult = astar.shortestPath(source, target);
        auto astarEnd = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> astarDuration = astarEnd - astarStart;
        
        std::vector<double> astarDistances = astarResult.first;
        std::vector<int> astarPredecessors = astarResult.second;
        
        std::vector<int> astarPath = astar.getPath(source, target, astarPredecessors);
        double astarDist = astarDistances[target];
        
        std::cout << "✓ A* completed in " << utils::formatTime(astarDuration.count()) << "\n";
        if (!astarPath.empty()) {
            std::cout << "Shortest distance: " << astarDist << std::endl;
            std::cout << "Path found (" << astarPath.size() << " nodes):\n";
            utils::printPathWithLabels(astarPath, graph);
        } else {
            std::cout << "✗ No path found from " << graph.getNodeLabel(source) 
                     << " to " << graph.getNodeLabel(target) << std::endl;
        }
        
        // Step 9: Compare results
        std::cout << "\n" << std::string(50, '=') << "\n";
        std::cout << "Comparison Results\n";
        std::cout << std::string(50, '=') << "\n";
        
        std::cout << "Dijkstra Time: " << utils::formatTime(dijkstraDuration.count()) << "\n";
        std::cout << "A* Time: " << utils::formatTime(astarDuration.count()) << "\n";
        
        double timeDiff = dijkstraDuration.count() - astarDuration.count();
        std::cout << "Time Difference: " << utils::formatTime(std::fabs(timeDiff));
        if (timeDiff > 0) {
            std::cout << " (A* is faster)\n";
        } else if (timeDiff < 0) {
            std::cout << " (Dijkstra is faster)\n";
        } else {
            std::cout << " (Same time)\n";
        }
        
        if (dijkstraDuration.count() > 0) {
            double percentage = (timeDiff / dijkstraDuration.count()) * 100;
            std::cout << "Performance difference: " << std::fabs(percentage) << "%\n";
        }
        
        // Step 10: Verify distances match (they should!)
        if (!dijkstraPath.empty() && !astarPath.empty()) {
            std::cout << "\nVerification:\n";
            std::cout << "Dijkstra distance: " << dijkstraDist << "\n";
            std::cout << "A* distance: " << astarDist << "\n";
            
            if (std::fabs(dijkstraDist - astarDist) < 0.0001) {
                std::cout << "✓ Both algorithms found the same shortest distance!\n";
            } else {
                std::cout << "⚠ Warning: Distances differ! There might be an issue.\n";
            }
        }
        
        // Step 11: Save results to file
        std::string resultsFile;
        std::cout << "\nEnter output filename (or press Enter for default 'results.txt'): ";
        std::getline(std::cin, resultsFile);
        
        if (resultsFile.empty()) {
            resultsFile = "results.txt";
        }
        
        utils::saveResultsToFile(resultsFile,
                               dijkstraDuration.count(),
                               astarDuration.count(),
                               dijkstraPath,
                               astarPath,
                               dijkstraDist,
                               astarDist,
                               graph);
        
        // Step 12: Ask user if they want to run additional tests
        std::cout << "\n" << std::string(50, '=') << "\n";
        std::cout << "Additional Analysis Options\n";
        std::cout << std::string(50, '=') << "\n";
        
        if (getYesNoInput("Do you want to run tests on random node pairs?")) {
            int numTests = getIntegerInput("How many random tests? (1-20): ", 1, 20);
            
            std::cout << "\nRunning " << numTests << " random tests...\n";
            std::cout << std::string(30, '-') << "\n";
            
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_int_distribution<> distr(0, maxNode);
            
            double totalDijkstraTime = 0;
            double totalAStarTime = 0;
            int successfulTests = 0;
            
            for (int i = 0; i < numTests; i++) {
                int s, t;
                
                // Get random nodes that are different
                do {
                    s = distr(gen);
                    t = distr(gen);
                } while (s == t);
                
                std::cout << "\nTest " << (i + 1) << ": " 
                         << graph.getNodeLabel(s) << " [" << s << "] -> " 
                         << graph.getNodeLabel(t) << " [" << t << "]\n";
                
                // Dijkstra
                auto start = std::chrono::high_resolution_clock::now();
                auto pathResult = dijkstra.shortestPath(s);
                auto end = std::chrono::high_resolution_clock::now();
                double dijkstraTime = std::chrono::duration<double>(end - start).count();
                totalDijkstraTime += dijkstraTime;
                
                // A*
                double astarTime = astar.runAndMeasureTime(s, t);
                totalAStarTime += astarTime;
                
                std::cout << "  Dijkstra: " << utils::formatTime(dijkstraTime) 
                         << ", A*: " << utils::formatTime(astarTime);
                
                if (dijkstraTime > astarTime) {
                    std::cout << " (A* faster by " 
                             << utils::formatTime(dijkstraTime - astarTime) << ")";
                } else {
                    std::cout << " (Dijkstra faster by " 
                             << utils::formatTime(astarTime - dijkstraTime) << ")";
                }
                std::cout << std::endl;
                
                successfulTests++;
            }
            
            if (successfulTests > 0) {
                std::cout << "\n" << std::string(30, '=') << "\n";
                std::cout << "Summary of " << successfulTests << " random tests:\n";
                std::cout << std::string(30, '-') << "\n";
                std::cout << "Average Dijkstra time: " << utils::formatTime(totalDijkstraTime / successfulTests) << "\n";
                std::cout << "Average A* time: " << utils::formatTime(totalAStarTime / successfulTests) << "\n";
                
                double avgTimeDiff = (totalDijkstraTime - totalAStarTime) / successfulTests;
                if (avgTimeDiff > 0) {
                    std::cout << "On average, A* is " << utils::formatTime(avgTimeDiff) << " faster\n";
                } else {
                    std::cout << "On average, Dijkstra is " << utils::formatTime(-avgTimeDiff) << " faster\n";
                }
            }
        }
        
        // Step 13: Ask if user wants to try another path
        std::cout << "\n" << std::string(50, '=') << "\n";
        if (getYesNoInput("Do you want to find another path with different nodes?")) {
            std::cout << "\nRestarting pathfinding...\n";
            // Note: In a real application, you might want to put this in a loop
            std::cout << "Please run the program again to try different nodes.\n";
        }
        
    } catch (const std::exception& e) {
        std::cerr << "\n❌ Error: " << e.what() << std::endl;
        return 1;
    }
    
    std::cout << "\n" << std::string(50, '=') << "\n";
    std::cout << "Program completed successfully!\n";
    std::cout << "Thank you for using Social Network Analysis Tool.\n";
    std::cout << std::string(50, '=') << "\n";
    
    return 0;
}