#pragma once
#include "graph.h"
#include <map>
 
// Main auto-layout algorithm
class LayoutAlgorithm {
private:
    Graph* graph;
    
    // layout params
    double node_width = 200.0;
    double node_height = 80.0;
    double horizontal_spacing = 150.0;
    double vertical_spacing = 100.0;
    
    // helper methods
    void assignLayers();
    void positionNodesInLayers();
    void calculateCoordinates();
    
    // find root nodes (no incoming edges)
    std::vector<int> findRootNodes();
    
    // BFS to assign layers
    void assignLayersBFS();
    
public:
    LayoutAlgorithm(Graph* g) : graph(g) {}
    
    // THE MAIN FUNCTION
    void applyLayout();
    
    void setSpacing(double h_space, double v_space) {
        horizontal_spacing = h_space;
        vertical_spacing = v_space;
    }
};