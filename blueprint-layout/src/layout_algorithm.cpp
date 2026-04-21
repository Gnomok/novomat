#include <regex>
#include "../include/layout_algorithm.h"
#include <queue>
#include <algorithm>
#include <set>
#include <map>

void LayoutAlgorithm::applyLayout() {
    // Step 1: assign each node to a layer (column)
    assignLayers();
    
    // Step 2: position nodes within each layer
    positionNodesInLayers();
    
    // Step 3: calculate actual x,y coordinates
    calculateCoordinates();
}

std::vector<int> LayoutAlgorithm::findRootNodes() {
    std::vector<int> roots;
    for(const auto& node : graph->getNodes()) {
        auto parents = graph->getParents(node.id);
        if(parents.empty()) {
            roots.push_back(node.id);
        }
    }
    std::vector<int> final_res = roots;
    return final_res;
}

void LayoutAlgorithm::assignLayersBFS(){
    auto roots = findRootNodes();

    std::queue<int> q;
    std::map<int, int> node_layers; // node_id -> layer

    //start with roots at layer 0
    for(int r : roots) {
        q.push(r);
        node_layers[r] = 0;
    }

    while(!q.empty()) {
        int current = q.front();
        q.pop();
        
        int current_layer = node_layers[current];
        auto children = graph->getChildren(current);
        
        for(int child : children) {
            // if child not visited or found a shorter path
            if(node_layers.find(child) == node_layers.end()) {
                node_layers[child] = current_layer + 1;
                q.push(child);
            } else {
                // update if we can place it in a later layer
                node_layers[child] = std::max(node_layers[child], current_layer + 1);
            }
        }
    }
    
    // apply layers to nodes
    for(auto& node : graph->getNodes()) {
        if(node_layers.find(node.id) != node_layers.end()) {
            node.layer = node_layers[node.id];
        } else {
            // if not reachable from roots, put in layer 0
            node.layer = 0;
        }
    }
}

void LayoutAlgorithm::assignLayers() {
    assignLayersBFS();
}

void LayoutAlgorithm::positionNodesInLayers() {
    // group nodes by layer
    std::map<int, std::vector<Node*>> layers;
    for(auto& node : graph->getNodes()) {
        layers[node.layer].push_back(&node);
    }
    
    // assign position within layer
    for(auto& [layer, nodes_in_layer] : layers) {
        for(size_t i = 0; i < nodes_in_layer.size(); i++) {
            nodes_in_layer[i]->pos_in_layer = i;
        }
    }
}

void LayoutAlgorithm::calculateCoordinates() {
    double start_x = 100.0;
    double start_y = 100.0;

    for(auto& node : graph->getNodes()) {
        // x based on layer
        node.x = start_x + node.layer * (node_width + horizontal_spacing);
        // y based on position in layer
        node.y = start_y + node.pos_in_layer * (node_height + vertical_spacing);
    }
}