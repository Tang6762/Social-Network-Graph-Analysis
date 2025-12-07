#ifndef UTILS_PARTB_HPP
#define UTILS_PARTB_HPP

#include <string>
#include <vector>
#include <chrono>
#include <functional>
#include <climits>  // Added for INT_MAX, INT_MIN
#include <cstdlib>  // Added for INT_MAX on some compilers
#include "GraphDP.hpp"

namespace utils {
    // Input validation
    int getIntegerInput(const std::string& prompt, int minValue = 0, int maxValue = INT_MAX);
    bool getYesNoInput(const std::string& prompt);
    
    // Display utilities
    void printPathDetails(const std::vector<int>& path, const GraphDP& graph);
    void printInfluenceDistribution(const GraphDP& graph, int bins = 10);
    
    // File utilities
    void ensureDirectoryExists(const std::string& path);
    
    // Algorithm utilities
    double measureAlgorithmTime(std::function<void()> algorithm);
    
    // Formatting
    std::string formatTime(double seconds);
    std::string formatLargeNumber(int number);
    
    // Analysis
    void analyzeInfluenceGraph(const GraphDP& graph);
}

#endif // UTILS_PARTB_HPP