# Social Network Analysis - Part A: Graph-Based Algorithms

## 📋 Project Overview

This project implements and compares two fundamental graph pathfinding algorithms (Dijkstra and A*) on a social network dataset. The goal is to find the shortest connection paths between users in a social network, where edge weights represent the "distance" between users (lower weight = stronger connection).

## 🏗️ Project Structure

```
Project-PartA/
├── src/
│   ├── Graph.cpp/hpp          # Graph representation and file I/O
│   ├── Dijkstra.cpp/hpp       # Dijkstra's algorithm implementation
│   ├── AStar.cpp/hpp          # A* algorithm implementation
│   ├── Heuristic.cpp/hpp      # Heuristic function for A*
│   ├── utils.cpp/hpp          # Utility functions and file operations
│   └── main.cpp              # Main driver program
├── data/
│   ├── social-network-proj-graph.txt     # Graph edges (nodes + weights)
│   ├── social-network-proj-LABELS.txt    # User ID to name mapping
│   └── social-network-proj-influences.txt # Influence scores (for Part B)
└── algorithm_results.txt      # Output file (generated after execution)
```

## 🚀 Quick Start

### Prerequisites
- **C++17** compatible compiler (g++/gcc, clang++, or MSVC)
- **Git** (for cloning the repository)
- **Basic command-line knowledge**

### Step-by-Step Execution

#### 1. Clone and Setup
```bash
# Clone the repository (if applicable)
git clone https://github.com/Abdullah-Noman56/Network-Analysis-Dijkstra-AStar-DP.git
cd Project-PartA

# Ensure data files are in the data/ directory
ls data/
# Should show:
# social-network-proj-graph.txt
# social-network-proj-LABELS.txt
# social-network-proj-influences.txt
```

#### 2. Compilation
```bash
# Method 1: Using g++ directly
g++ -std=c++17 -o PartA src/*.cpp -I./src

# Method 2: Using CMake (if CMakeLists.txt is provided)
mkdir build
cd build
cmake ..
make
```

#### 3. Execution
```bash
# Run the compiled program
./PartA

# Or if using CMake build
./build/PartA
```

## 📊 Dataset Description

### Files Used in Part A:

1. **social-network-proj-graph.txt**
   - Format: `node1 node2 weight`
   - Represents undirected weighted edges between users
   - **Size**: 120,000 edges, 40,000 nodes
   - Example:
     ```
     0 4262 35    # User 0 ↔ User 4262 with weight 35
     0 5159 17    # User 0 ↔ User 5159 with weight 17
     ```

2. **social-network-proj-LABELS.txt**
   - Format: `node_id user_name`
   - Maps numeric IDs to actual user names
   - Example:
     ```
     0 Christopher Kelly
     1 Cynthia Martinez
     2 Virginia Jennings
     ```

### Files Reserved for Part B:
- **social-network-proj-influences.txt**: User influence scores for dynamic programming

## ⚙️ Technical Implementation

### 1. Graph Representation
- **Data Structure**: Adjacency List using `std::unordered_map`
- **Type**: Undirected weighted graph
- **Memory Optimization**: Stores only existing edges for sparse graphs

### 2. Algorithms Implemented

#### **Dijkstra's Algorithm** (`Dijkstra.cpp/hpp`)
- **Purpose**: Finds shortest paths from a source to all nodes
- **Time Complexity**: O((V+E) log V) with priority queue
- **Key Features**:
  - Uses min-heap priority queue
  - Tracks distances and predecessors
  - Handles large graphs efficiently

#### **A* Algorithm** (`AStar.cpp/hpp`)
- **Purpose**: Finds shortest path from source to specific target
- **Heuristic**: Number of direct connections (neighbors) for each node
- **Formula**: f(n) = g(n) + h(n)
  - g(n): Actual cost from source to node n
  - h(n): Heuristic estimate (neighbor count)
- **Time Complexity**: O((V+E) log V) in worst case

#### **Heuristic Function** (`Heuristic.cpp/hpp`)
- **Implementation**: Precomputes neighbor counts for all nodes
- **Admissibility**: The heuristic is admissible (never overestimates)
- **Efficiency**: O(1) lookup during A* execution

### 3. Core Classes

#### **Graph Class** (`Graph.hpp/cpp`)
```cpp
class Graph {
    // Core functionality
    void addEdge(int u, int v, double weight);
    void loadLabelsFromFile(const std::string& filename);
    std::string getNodeLabel(int node) const;
    
    // File operations
    static Graph loadFromFile(const std::string& filename);
    void printGraph(int limit = 10) const;
};
```

#### **Dijkstra Class** (`Dijkstra.hpp/cpp`)
```cpp
class Dijkstra {
    std::pair<std::vector<double>, std::vector<int>> shortestPath(int source);
    std::vector<int> getPath(int source, int target, 
                             const std::vector<int>& predecessors);
};
```

#### **AStar Class** (`AStar.hpp/cpp`)
```cpp
class AStar {
    std::pair<std::vector<double>, std::vector<int>> shortestPath(int source, 
                                                                  int target);
    double runAndMeasureTime(int source, int target);
};
```

## 🔍 How It Works

### Execution Flow:
1. **Graph Loading**: Reads 120,000 edges from `social-network-proj-graph.txt`
2. **Label Loading**: Maps 40,000 node IDs to user names
3. **Heuristic Precomputation**: Calculates neighbor counts for all nodes
4. **Algorithm Execution**:
   - Runs Dijkstra from source node 0
   - Runs A* from source 0 to target 1000
5. **Comparison**: Measures and compares execution times
6. **Results**: Saves detailed comparison to `algorithm_results.txt`

### Sample Output:
```
========================================
Social Network Analysis - Part A (Enhanced)
========================================

Loading graph from file...
Found graph file at: data/social-network-proj-graph.txt
Loaded 100000 edges...
Graph loaded successfully!
Total edges: 120000
Total nodes: 40000

Loading user labels from file...
Found labels file at: data/social-network-proj-LABELS.txt
Labels loaded successfully! (40000 labels)

Running Algorithms
Source: Christopher Kelly [0]
Target: [Target User Name] [1000]

Running Dijkstra Algorithm...
Dijkstra completed in 142.254 ms
Shortest distance: 107
Path found: 
Path (Names): Christopher Kelly -> [Name2] -> [Name3] -> ... -> [Target Name]
Path (IDs): 0 -> 5159 -> 26156 -> ... -> 1000

Running A* Algorithm...
A* completed in 101.319 ms
...
Comparison Results
Dijkstra Time: 142.254 ms
A* Time: 101.319 ms
Time Difference: 40.935 ms (A* is faster)
Performance difference: 28.776%
```

## 📈 Performance Analysis

### Expected Results:
- **Dijkstra**: Explores all nodes reachable from source
- **A***: Focuses search toward target using heuristic
- **Typical Speedup**: A* is 20-40% faster for targeted searches
- **Memory Usage**: Both algorithms use O(V) additional memory

### Time Complexity Comparison:
| Algorithm | Best Case | Worst Case | Space Complexity |
|-----------|-----------|------------|------------------|
| Dijkstra  | O((V+E) log V) | O((V+E) log V) | O(V) |
| A*        | O(E)      | O((V+E) log V) | O(V) |

### Why A* is Faster:
1. **Heuristic Guidance**: Directs search toward target
2. **Pruning**: Avoids exploring irrelevant paths
3. **Early Termination**: Stops when target is found

## 🎯 Customization Options

### Modify Source/Target Nodes:
Edit `main.cpp` lines:
```cpp
int source = 0;      // Change source node ID
int target = 1000;   // Change target node ID
```

### Adjust Test Parameters:
```cpp
int numTests = 3;    // Number of random tests
int limit = 5;       // Number of items to display
```

### Change Output File:
```cpp
utils::saveResultsToFile("custom_results.txt", ...);
```

## 🧪 Testing & Validation

### Verification Steps:
1. **Path Consistency**: Both algorithms should find identical shortest distances
2. **Time Measurement**: Uses `std::chrono::high_resolution_clock` for precision
3. **Random Testing**: Tests on multiple random node pairs
4. **Error Handling**: Comprehensive exception handling and file validation

### Test Commands:
```bash
# Run with different source/target nodes
./PartA

# Check memory usage (Linux/Mac)
valgrind --leak-check=full ./PartA

# Performance profiling (Linux)
perf stat ./PartA
```

## 📝 Output Files

### algorithm_results.txt
Contains:
- Execution times for both algorithms
- Shortest paths with user names and IDs
- Distance comparisons
- Graph statistics
- Performance analysis

### Sample Output Snippet:
```
===== Algorithm Comparison Results =====

Dijkstra Algorithm:
  Execution Time: 142.254 ms
  Shortest Distance: 107
  Path Length: 9 nodes
  Path (Names): Christopher Kelly -> Jamie Frederick -> ... -> [Target]
  Path (IDs): 0 -> 5159 -> 26156 -> ... -> 1000

A* Algorithm:
  Execution Time: 101.319 ms
  Shortest Distance: 107
  Path Length: 9 nodes
  Path (Names): Christopher Kelly -> Jamie Frederick -> ... -> [Target]
  Path (IDs): 0 -> 5159 -> 26156 -> ... -> 1000

Comparison:
  Time Difference: 40.935 ms
  A* is 28.776% faster than Dijkstra
```

## 🔧 Troubleshooting

### Common Issues:

1. **"Cannot open file" error**
   ```bash
   # Ensure files are in correct location
   cp social-network-proj-graph.txt data/
   cp social-network-proj-LABELS.txt data/
   ```

2. **Compilation errors**
   ```bash
   # Check compiler version
   g++ --version
   
   # Ensure C++17 support
   g++ -std=c++17 -o PartA src/*.cpp -I./src
   ```

3. **Slow execution**
   - The graph has 120,000 edges - expect 100-200ms per algorithm run
   - Reduce `numTests` in `main.cpp` for faster testing

4. **Memory issues**
   ```bash
   # Compile with optimization
   g++ -std=c++17 -O2 -o PartA src/*.cpp -I./src
   ```

### Debug Mode:
```cpp
// Enable debug output in main.cpp
#define DEBUG 1  // Add at top of file

// Or compile with debug symbols
g++ -std=c++17 -o PartA src/*.cpp -I./src
```

## 📚 Algorithm Details

### Dijkstra's Algorithm Pseudocode:
```
function Dijkstra(graph, source):
    dist[source] = 0
    create priority queue Q
    
    for each vertex v in graph:
        if v ≠ source:
            dist[v] = INFINITY
        Q.add_with_priority(v, dist[v])
    
    while Q is not empty:
        u = Q.extract_min()
        for each neighbor v of u:
            alt = dist[u] + weight(u, v)
            if alt < dist[v]:
                dist[v] = alt
                Q.decrease_priority(v, alt)
    
    return dist
```

### A* Algorithm Pseudocode:
```
function AStar(graph, source, target):
    openSet = {source}
    gScore[source] = 0
    fScore[source] = h(source)
    
    while openSet is not empty:
        current = node in openSet with lowest fScore
        if current == target:
            return reconstruct_path(cameFrom, current)
        
        openSet.remove(current)
        for each neighbor of current:
            tentative_gScore = gScore[current] + weight(current, neighbor)
            if tentative_gScore < gScore[neighbor]:
                cameFrom[neighbor] = current
                gScore[neighbor] = tentative_gScore
                fScore[neighbor] = gScore[neighbor] + h(neighbor)
                if neighbor not in openSet:
                    openSet.add(neighbor)
    
    return failure
```

## 🎓 Academic Relevance

This implementation demonstrates:
1. **Graph Theory Applications**: Social network analysis
2. **Algorithm Design**: Comparative analysis of pathfinding algorithms
3. **Heuristic Design**: Admissible heuristic construction
4. **Performance Analysis**: Empirical vs theoretical complexity
5. **C++ Best Practices**: Memory management, STL usage, modular design

## 📁 File Descriptions

| File | Purpose | Key Functions |
|------|---------|---------------|
| `Graph.cpp/hpp` | Graph data structure | `loadFromFile()`, `getNeighbors()`, `getNodeLabel()` |
| `Dijkstra.cpp/hpp` | Dijkstra implementation | `shortestPath()`, `getPath()` |
| `AStar.cpp/hpp` | A* implementation | `shortestPath()`, `runAndMeasureTime()` |
| `Heuristic.cpp/hpp` | Heuristic calculator | `getHeuristic()`, constructor |
| `utils.cpp/hpp` | Utilities | `printPath()`, `saveResultsToFile()`, `formatTime()` |
| `main.cpp` | Driver program | Main execution flow |
| `CMakeLists.txt` | Build configuration | CMake project file |

## 🔮 Future Enhancements

Potential improvements:
1. **Better Heuristics**: Use influence scores or Jaccard similarity
2. **Parallel Processing**: Multi-threaded Dijkstra for multiple sources
3. **Visualization**: Graph visualization using Graphviz
4. **Benchmarking**: Compare with Bellman-Ford, Floyd-Warshall
5. **Web Interface**: REST API for path queries

## 📄 License & Attribution

This project is developed for educational purposes as part of the CS-2009 Design and Analysis of Algorithms course. Please adhere to academic integrity guidelines when using this code.

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch
3. Commit changes
4. Push to branch
5. Create Pull Request

## 📧 Support

For questions or issues:
1. Check the troubleshooting section
2. Review code comments
3. Contact the development team

---

**Note**: This implementation successfully demonstrates Dijkstra vs A* comparison on a real-world social network dataset with 40,000 users and 120,000 connections, providing both algorithmic insights and practical performance analysis.
