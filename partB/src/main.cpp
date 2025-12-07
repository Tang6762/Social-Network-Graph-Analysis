#include <iostream>
#include <chrono>
#include <string>
#include <vector>
#include <climits>
#include "GraphDP.hpp"
#include "InfluenceAnalyzer.hpp"
#include "utils.hpp"

int main() {
    std::cout << "========================================\n";
    std::cout << "Social Network Analysis - Part B\n";
    std::cout << "Dynamic Programming: Longest Increasing Influence Path\n";
    std::cout << "========================================\n\n";
    
    try {
        // Step 1: Load all data files
        std::cout << "Step 1: Loading data files...\n";
        std::cout << std::string(40, '-') << std::endl;
        
        // Load graph structure (without weights)
        std::cout << "Loading graph structure...\n";
        GraphDP graph = GraphDP::loadGraphFromFile("../data/social-network-proj-graph.txt");
        
        // Load labels
        std::cout << "\nLoading user labels...\n";
        graph.loadLabelsFromFile("../data/social-network-proj-LABELS.txt");
        
        // Load influence scores
        std::cout << "\nLoading influence scores...\n";
        graph.loadInfluencesFromFile("../data/social-network-proj-influences.txt");
        
        // Display graph information
        graph.printGraphInfo();
        
        // Step 2: Analyze influence distribution
        std::cout << "\nStep 2: Analyzing influence data...\n";
        std::cout << std::string(40, '-') << std::endl;
        
        utils::analyzeInfluenceGraph(graph);
        
        // Show sample influences
        if (utils::getYesNoInput("\nDo you want to see sample influence scores?")) {
            int limit = utils::getIntegerInput("How many to display? (1-50): ", 1, 50);
            graph.printInfluences(limit);
        }
        
        // Step 3: Initialize the analyzer
        std::cout << "\nStep 3: Initializing influence analyzer...\n";
        std::cout << std::string(40, '-') << std::endl;
        
        InfluenceAnalyzer analyzer(graph);
        
        // Step 4: Run the algorithm
        std::cout << "\nStep 4: Finding longest increasing influence path...\n";
        std::cout << std::string(40, '-') << std::endl;
        
        std::cout << "Running dynamic programming algorithm...\n";
        std::pair<double, std::pair<int, std::vector<int>>> resultPair = analyzer.runAndMeasure();
        double timeTaken = resultPair.first;
        std::pair<int, std::vector<int>> result = resultPair.second;
        int maxLength = result.first;
        std::vector<int> path = result.second;
        
        std::cout << "Algorithm completed in " << utils::formatTime(timeTaken) << "\n";
        std::cout << "Maximum path length: " << maxLength << " nodes\n";
        
        // Step 5: Display results
        std::cout << "\nStep 5: Results\n";
        std::cout << std::string(40, '-') << std::endl;
        
        if (!path.empty()) {
            std::cout << "Longest increasing influence path found!\n\n";
            utils::printPathDetails(path, graph);
            
            // Show DP table if requested
            if (utils::getYesNoInput("\nDo you want to see the DP table (first 20 nodes)?")) {
                analyzer.printDPTable(20);
            }
        } else {
            std::cout << "No increasing influence path found in the graph.\n";
            std::cout << "This might mean there are no paths where influence strictly increases.\n";
        }
        
        // Step 6: Alternative analysis options
        std::cout << "\nStep 6: Additional Analysis\n";
        std::cout << std::string(40, '-') << std::endl;
        
        if (utils::getYesNoInput("Do you want to find longest path from a specific node?")) {
            int maxNode = graph.getNumNodes() - 1;
            int startNode = utils::getIntegerInput(
                "Enter starting node ID (0-" + std::to_string(maxNode) + "): ", 
                0, maxNode);
            
            if (graph.hasInfluenceScore(startNode)) {
                try {
                    std::pair<int, std::vector<int>> specificResult = analyzer.findLongestPathFromNode(startNode);
                    int length = specificResult.first;
                    std::vector<int> specificPath = specificResult.second;
                    
                    std::cout << "\nLongest path from " << graph.getNodeLabel(startNode) 
                             << " [" << startNode << "]:\n";
                    std::cout << "Length: " << length << " nodes\n";
                    
                    if (!specificPath.empty()) {
                        utils::printPathDetails(specificPath, graph);
                    }
                } catch (const std::exception& e) {
                    std::cerr << "Error finding path from node " << startNode << ": " << e.what() << std::endl;
                }
            } else {
                std::cout << "Node " << startNode << " does not have an influence score.\n";
            }
        }
        
        // Find possible start nodes
        if (utils::getYesNoInput("\nDo you want to see nodes that could start long paths?")) {
            std::vector<int> startNodes = analyzer.findPossibleStartNodes();
            
            std::cout << "\nNodes that could start long paths (no neighbor with smaller influence):\n";
            std::cout << "Found " << startNodes.size() << " potential start nodes\n";
            
            int limit = std::min(10, static_cast<int>(startNodes.size()));
            for (int i = 0; i < limit; i++) {
                int node = startNodes[i];
                std::cout << "  " << graph.getNodeLabel(node) << " [" << node 
                         << ", Influence: " << graph.getInfluenceScore(node) << "]\n";
            }
            
            if (startNodes.size() > limit) {
                std::cout << "  ... and " << (startNodes.size() - limit) << " more\n";
            }
        }
        
        // Step 7: Save results
        std::cout << "\nStep 7: Saving Results\n";
        std::cout << std::string(40, '-') << std::endl;
        
        std::string filename;
        std::cout << "Enter output filename (or press Enter for default 'influence_results.txt'): ";
        std::getline(std::cin, filename);
        
        if (filename.empty()) {
            filename = "influence_results.txt";
        }
        
        analyzer.saveResultsToFile(filename, path, maxLength, timeTaken);
        
        // Step 8: Performance analysis
        std::cout << "\nStep 8: Performance Analysis\n";
        std::cout << std::string(40, '-') << std::endl;
        
        std::cout << "Algorithm: Dynamic Programming with Memoization\n";
        std::cout << "Time Complexity: O(V + E) where V = vertices, E = edges\n";
        std::cout << "Space Complexity: O(V) for DP table\n";
        std::cout << "Actual execution time: " << utils::formatTime(timeTaken) << "\n";
        
        if (!path.empty()) {
            std::cout << "\nPath Efficiency Metrics:\n";
            std::cout << "  Nodes explored: " << graph.getNumNodes() << "\n";
            std::cout << "  Path length found: " << path.size() << "\n";
            std::cout << "  Time per node: " << utils::formatTime(timeTaken / graph.getNumNodes()) << "\n";
        }
        
    } catch (const std::exception& e) {
        std::cerr << "\nError: " << e.what() << std::endl;
        return 1;
    }
    
    std::cout << "\n" << std::string(50, '=') << "\n";
    std::cout << "Part B completed successfully!\n";
    std::cout << "Thank you for using the Influence Analysis Tool.\n";
    std::cout << std::string(50, '=') << "\n";
    
    return 0;
}