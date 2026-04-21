#pragma once
#include <string>
#include <vector>
 
struct Node {
    int id;
    std::string name;
    double x;
    double y;
    
    // for layout purposes
    int layer;  // which column
    int pos_in_layer;  // position within column
    
    Node() : id(0), x(0), y(0), layer(-1), pos_in_layer(-1) {}
    Node(int _id, const std::string& _name, double _x, double _y) 
        : id(_id), name(_name), x(_x), y(_y), layer(-1), pos_in_layer(-1) {}
};
 
struct Edge {
    int from;
    int to;
    
    Edge(int f, int t) : from(f), to(t) {}
};

class Graph {
    private:
        std::vector<Node> nodes;
        std::vector<Edge> edges;
    public:
        void addNode(const Node& node);
        void addEdge(int from, int to);
    
        std::vector<Node>& getNodes() { return nodes; }
        const std::vector<Node>& getNodes() const { return nodes; }
    
        std::vector<Edge>& getEdges() { return edges; }
        const std::vector<Edge>& getEdges() const { return edges; }
    
        Node* findNodeById(int id);
    
        // get children of a node
        std::vector<int> getChildren(int node_id) const;
    
        // get parents of a node
        std::vector<int> getParents(int node_id) const;
};