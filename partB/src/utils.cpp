#include "utils.hpp"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <map>
#include <cmath>

#ifdef _WIN32
    #include <direct.h>
    #define MKDIR(dir) _mkdir(dir)
#else
    #include <sys/stat.h>
    #include <sys/types.h>
    #define MKDIR(dir) mkdir(dir, 0777)
#endif

int utils::getIntegerInput(const std::string& prompt, int minValue, int maxValue) {
    int value;
    std::string input;
    
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        
        // Check for empty input (user just pressed Enter)
        if (input.empty()) {
            std::cout << "Please enter a value." << std::endl;
            continue;
        }
        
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

bool utils::getYesNoInput(const std::string& prompt) {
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

void utils::printPathDetails(const std::vector<int>& path, const GraphDP& graph) {
    if (path.empty()) {
        std::cout << "Empty path" << std::endl;
        return;
    }
    
    std::cout << "\nPath Details (" << path.size() << " nodes):\n";
    std::cout << std::string(70, '=') << std::endl;
    
    for (size_t i = 0; i < path.size(); i++) {
        int node = path[i];
        std::cout << std::setw(3) << (i + 1) << ". " 
                 << std::setw(25) << std::left << graph.getNodeLabel(node) 
                 << " [ID: " << std::setw(6) << node 
                 << ", Influence: " << std::setw(3) << graph.getInfluenceScore(node) << "]";
        
        if (i < path.size() - 1) {
            int nextNode = path[i + 1];
            int diff = graph.getInfluenceScore(nextNode) - graph.getInfluenceScore(node);
            std::cout << "  -> (+" << diff << ")";
        }
        std::cout << std::endl;
    }
    
    std::cout << std::string(70, '=') << std::endl;
    std::cout << "Total influence increase: " 
             << graph.getInfluenceScore(path.back()) - graph.getInfluenceScore(path.front())
             << " points" << std::endl;
}

void utils::printInfluenceDistribution(const GraphDP& graph, int bins) {
    const auto& influences = graph.getInfluenceScores();
    
    if (influences.empty()) {
        std::cout << "No influence scores available." << std::endl;
        return;
    }
    
    // Find min and max influence
    int minInf = INT_MAX, maxInf = INT_MIN;
    for (const auto& pair : influences) {
        minInf = std::min(minInf, pair.second);
        maxInf = std::max(maxInf, pair.second);
    }
    
    std::cout << "\nInfluence Score Distribution:\n";
    std::cout << "Min: " << minInf << ", Max: " << maxInf << ", Total nodes: " << influences.size() << "\n";
    std::cout << std::string(50, '-') << std::endl;
    
    // Create bins
    double binWidth = (maxInf - minInf + 1.0) / bins;
    std::vector<int> binCounts(bins, 0);
    
    for (const auto& pair : influences) {
        int binIndex = std::min(static_cast<int>((pair.second - minInf) / binWidth), bins - 1);
        binCounts[binIndex]++;
    }
    
    // Print histogram
    int maxCount = *std::max_element(binCounts.begin(), binCounts.end());
    
    for (int i = 0; i < bins; i++) {
        int rangeStart = minInf + static_cast<int>(i * binWidth);
        int rangeEnd = minInf + static_cast<int>((i + 1) * binWidth) - 1;
        
        std::cout << std::setw(4) << rangeStart << "-" << std::setw(4) << rangeEnd << ": "
                 << std::setw(5) << binCounts[i] << " |";
        
        // Bar chart
        int barLength = static_cast<int>(50.0 * binCounts[i] / maxCount);
        for (int j = 0; j < barLength; j++) {
            std::cout << "#";
        }
        std::cout << std::endl;
    }
}

void utils::ensureDirectoryExists(const std::string& path) {
#ifdef _WIN32
    _mkdir(path.c_str());
#else
    mkdir(path.c_str(), 0777);
#endif
}

double utils::measureAlgorithmTime(std::function<void()> algorithm) {
    auto start = std::chrono::high_resolution_clock::now();
    algorithm();
    auto end = std::chrono::high_resolution_clock::now();
    
    std::chrono::duration<double> duration = end - start;
    return duration.count();
}

std::string utils::formatTime(double seconds) {
    if (seconds < 0.001) {
        return std::to_string(seconds * 1000000) + " us";
    } else if (seconds < 1.0) {
        return std::to_string(seconds * 1000) + " ms";
    } else {
        return std::to_string(seconds) + " s";
    }
}

std::string utils::formatLargeNumber(int number) {
    std::string numStr = std::to_string(number);
    std::string result;
    
    int count = 0;
    for (int i = numStr.length() - 1; i >= 0; i--) {
        result = numStr[i] + result;
        count++;
        if (count % 3 == 0 && i > 0) {
            result = "," + result;
        }
    }
    
    return result;
}

void utils::analyzeInfluenceGraph(const GraphDP& graph) {
    const auto& influences = graph.getInfluenceScores();
    
    if (influences.empty()) {
        std::cout << "No influence data to analyze." << std::endl;
        return;
    }
    
    // Calculate statistics
    double sum = 0;
    int minInf = INT_MAX, maxInf = INT_MIN;
    std::map<int, int> frequency;
    
    for (const auto& pair : influences) {
        int influence = pair.second;
        sum += influence;
        minInf = std::min(minInf, influence);
        maxInf = std::max(maxInf, influence);
        frequency[influence]++;
    }
    
    double mean = sum / influences.size();
    
    // Calculate median
    std::vector<int> sortedInfluences;
    for (const auto& pair : influences) {
        sortedInfluences.push_back(pair.second);
    }
    std::sort(sortedInfluences.begin(), sortedInfluences.end());
    double median = sortedInfluences.size() % 2 == 0 
        ? (sortedInfluences[sortedInfluences.size()/2 - 1] + sortedInfluences[sortedInfluences.size()/2]) / 2.0
        : sortedInfluences[sortedInfluences.size()/2];
    
    // Calculate variance
    double variance = 0;
    for (const auto& pair : influences) {
        variance += std::pow(pair.second - mean, 2);
    }
    variance /= influences.size();
    double stddev = std::sqrt(variance);
    
    // Most common influence
    int mostCommon = frequency.begin()->first;
    int maxFreq = frequency.begin()->second;
    for (const auto& pair : frequency) {
        if (pair.second > maxFreq) {
            mostCommon = pair.first;
            maxFreq = pair.second;
        }
    }
    
    std::cout << "\nInfluence Statistics:\n";
    std::cout << std::string(40, '=') << std::endl;
    std::cout << "Total nodes with influence: " << formatLargeNumber(influences.size()) << std::endl;
    std::cout << "Mean influence: " << std::fixed << std::setprecision(2) << mean << std::endl;
    std::cout << "Median influence: " << median << std::endl;
    std::cout << "Standard deviation: " << std::fixed << std::setprecision(2) << stddev << std::endl;
    std::cout << "Minimum influence: " << minInf << std::endl;
    std::cout << "Maximum influence: " << maxInf << std::endl;
    std::cout << "Range: " << (maxInf - minInf) << std::endl;
    std::cout << "Most common influence: " << mostCommon << " (appears " << maxFreq << " times)" << std::endl;
}