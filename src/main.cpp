#include <iostream>
#include <chrono>
#include <random>
#include <cmath>
#include "Graph.hpp"
#include "Dijkstra.hpp"
#include "Heuristic.hpp"
#include "AStar.hpp"
#include "utils.hpp"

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
        
        // Step 3: Print graph info
        std::cout << "\nGraph Information:\n";
        std::cout << "Number of nodes: " << graph.getNumNodes() << std::endl;
        std::cout << "Number of nodes with labels: " << graph.getLabels().size() << std::endl;
        
        std::cout << "\nFirst few users with labels:\n";
        graph.printLabels(5);
        
        std::cout << "\nFirst few connections (for verification):\n";
        graph.printGraph(3);
        
        // Step 4: Create heuristic
        std::cout << "\nCreating heuristic (number of neighbors)...\n";
        Heuristic heuristic(graph);
        std::cout << "First few heuristic values:\n";
        heuristic.printHeuristics(5);
        
        // Step 5: Initialize algorithms
        Dijkstra dijkstra(graph);
        AStar astar(graph, heuristic);
        
        // Step 6: Choose source and target nodes
        int source = 0;
        int target = 1000; // Choose a target node that exists
        
        std::cout << "\n========================================\n";
        std::cout << "Running Algorithms\n";
        std::cout << "Source: " << graph.getNodeLabel(source) << " [" << source << "]\n";
        std::cout << "Target: " << graph.getNodeLabel(target) << " [" << target << "]\n";
        std::cout << "========================================\n\n";
        
        // Step 7: Run Dijkstra
        std::cout << "Running Dijkstra Algorithm...\n";
        auto dijkstraStart = std::chrono::high_resolution_clock::now();
        std::pair<std::vector<double>, std::vector<int>> dijkstraResult = dijkstra.shortestPath(source);
        auto dijkstraEnd = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> dijkstraDuration = dijkstraEnd - dijkstraStart;
        
        std::vector<double> dijkstraDistances = dijkstraResult.first;
        std::vector<int> dijkstraPredecessors = dijkstraResult.second;
        
        std::vector<int> dijkstraPath = dijkstra.getPath(source, target, dijkstraPredecessors);
        double dijkstraDist = dijkstraDistances[target];
        
        std::cout << "Dijkstra completed in " << utils::formatTime(dijkstraDuration.count()) << "\n";
        if (!dijkstraPath.empty()) {
            std::cout << "Shortest distance: " << dijkstraDist << std::endl;
            std::cout << "Path found: \n";
            utils::printPathWithLabels(dijkstraPath, graph);
        } else {
            std::cout << "No path found from " << graph.getNodeLabel(source) 
                     << " to " << graph.getNodeLabel(target) << std::endl;
        }
        
        // Step 8: Run A*
        std::cout << "\nRunning A* Algorithm...\n";
        auto astarStart = std::chrono::high_resolution_clock::now();
        std::pair<std::vector<double>, std::vector<int>> astarResult = astar.shortestPath(source, target);
        auto astarEnd = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> astarDuration = astarEnd - astarStart;
        
        std::vector<double> astarDistances = astarResult.first;
        std::vector<int> astarPredecessors = astarResult.second;
        
        std::vector<int> astarPath = astar.getPath(source, target, astarPredecessors);
        double astarDist = astarDistances[target];
        
        std::cout << "A* completed in " << utils::formatTime(astarDuration.count()) << "\n";
        if (!astarPath.empty()) {
            std::cout << "Shortest distance: " << astarDist << std::endl;
            std::cout << "Path found: \n";
            utils::printPathWithLabels(astarPath, graph);
        } else {
            std::cout << "No path found from " << graph.getNodeLabel(source) 
                     << " to " << graph.getNodeLabel(target) << std::endl;
        }
        
        // Step 9: Compare results
        std::cout << "\n========================================\n";
        std::cout << "Comparison Results\n";
        std::cout << "========================================\n";
        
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
        utils::saveResultsToFile("algorithm_results.txt",
                               dijkstraDuration.count(),
                               astarDuration.count(),
                               dijkstraPath,
                               astarPath,
                               dijkstraDist,
                               astarDist,
                               graph);
        
        // Step 12: Additional analysis - run on multiple random pairs
        std::cout << "\n========================================\n";
        std::cout << "Additional Analysis (Random Pairs)\n";
        std::cout << "========================================\n";
        
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> distr(0, graph.getNumNodes() - 1);
        
        int numTests = 3; // Reduced for faster testing
        double totalDijkstraTime = 0;
        double totalAStarTime = 0;
        
        for (int i = 0; i < numTests; i++) {
            int s = distr(gen);
            int t = distr(gen);
            
            // Skip if same node
            if (s == t) {
                i--;
                continue;
            }
            
            std::cout << "\nTest " << (i + 1) << ": " 
                     << graph.getNodeLabel(s) << " [" << s << "] -> " 
                     << graph.getNodeLabel(t) << " [" << t << "]\n";
            
            // Dijkstra
            auto start = std::chrono::high_resolution_clock::now();
            dijkstra.shortestPath(s);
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
        }
        
        std::cout << "\nAverage times over " << numTests << " random pairs:\n";
        std::cout << "Dijkstra: " << utils::formatTime(totalDijkstraTime / numTests) << "\n";
        std::cout << "A*: " << utils::formatTime(totalAStarTime / numTests) << "\n";
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    std::cout << "\n========================================\n";
    std::cout << "Program completed successfully!\n";
    std::cout << "Check 'algorithm_results.txt' for detailed results.\n";
    std::cout << "========================================\n";
    
    return 0;
}