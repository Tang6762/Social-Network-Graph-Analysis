#ifndef UTILS_HPP
#define UTILS_HPP

#include <vector>
#include <string>
#include <chrono>
#include <functional>
#include <cmath>
#include "Graph.hpp"

namespace utils {
    void printPath(const std::vector<int>& path, const Graph& graph);
    void printPathWithLabels(const std::vector<int>& path, const Graph& graph);
    double measureTime(std::function<void()> func);
    std::string formatTime(double seconds);
    void saveResultsToFile(const std::string& filename, 
                          double dijkstraTime, 
                          double astarTime, 
                          const std::vector<int>& dijkstraPath,
                          const std::vector<int>& astarPath,
                          double dijkstraDist,
                          double astarDist,
                          const Graph& graph);
}

#endif // UTILS_HPP