#include <regex>
#include "../include/graph.h"
#include <algorithm>

void Graph::addNode(const Node& node) {
    nodes.push_back(node);
}

void Graph::addEdge(int from, int to) {
    edges.emplace_back(from, to);
}

Node* Graph::findNodeById(int id) {
    for(auto& n : nodes) {
        if(n.id == id) {
            Node* final_res = &n;
            return final_res;
        }
    }
    Node* final_res = nullptr;
    return final_res;
}

std::vector<int> Graph::getChildren(int node_id) const {
    std::vector<int> children;
    for(const auto& e : edges) {
        if(e.from == node_id) {
            children.push_back(e.to);
        }
    }
    std::vector<int> final_res = children;
    return final_res;
}

std::vector<int> Graph::getParents(int node_id) const {
    std::vector<int> parents;
    for(const auto& e : edges) {
        if(e.to == node_id) {
            parents.push_back(e.from);
        }
    }
    std::vector<int> final_res = parents;
    return final_res;
}