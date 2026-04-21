#include <regex>
#include "../include/json_handler.h"
#include <fstream>
#include <sstream>
#include <iostream>

//this is a very basic JSON handler for this specific format 
//In a real project i would use a real JSON library

Graph JsonHandler::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    std::stringstream buffer;
    buffer << file.rdbuf();

    Graph final_res = parseJson(buffer.str());
    return final_res;
}

void JsonHandler::saveToFile(const Graph& graph, const std::string& filename) {
    std::ofstream file(filename);
    file << toJson(graph);
}

//simple parser for our specific JSON format
Graph JsonHandler::parseJson(const std::string& json_str) {
    Graph g;
    
    // find nodes array
    size_t nodes_start = json_str.find("\"nodes\"");
    size_t nodes_bracket = json_str.find("[", nodes_start);
    size_t nodes_end = json_str.find("]", nodes_bracket);
    std::string nodes_section = json_str.substr(nodes_bracket, nodes_end - nodes_bracket);

    // parse nodes and loks for {...} blocks
    size_t pos = 0;
    while(true) {
        size_t open = nodes_section.find("{", pos);
        if(open == std::string::npos) break;
        
        size_t close = nodes_section.find("}", open);
        std::string node_str = nodes_section.substr(open, close - open + 1);
        
        // extract id
        int id = 0;
        size_t id_pos = node_str.find("\"id\"");
        if(id_pos != std::string::npos) {
            size_t colon = node_str.find(":", id_pos);
            size_t comma = node_str.find(",", colon);
            std::string id_str = node_str.substr(colon + 1, comma - colon - 1);
            id = std::stoi(id_str);
        }
        // extract name
        std::string name;
        size_t name_pos = node_str.find("\"name\"");
        if(name_pos != std::string::npos) {
            size_t quote1 = node_str.find("\"", name_pos + 6);
            size_t quote2 = node_str.find("\"", quote1 + 1);
            name = node_str.substr(quote1 + 1, quote2 - quote1 - 1);
        }
        // x and y (default to 0)
        double x = 0, y = 0;
        
        Node node(id, name, x, y);
        g.addNode(node);
        
        pos = close + 1;
    }

    // parse edges
    size_t edges_start = json_str.find("\"edges\"");
    if(edges_start != std::string::npos) {
        size_t edges_bracket = json_str.find("[", edges_start);
        size_t edges_end = json_str.find("]", edges_bracket);
        
        std::string edges_section = json_str.substr(edges_bracket, edges_end - edges_bracket);
        
        pos = 0;
        while(true) {
            size_t open = edges_section.find("{", pos);
            if(open == std::string::npos) break;
            
            size_t close = edges_section.find("}", open);
            std::string edge_str = edges_section.substr(open, close - open + 1);
            
            int from = 0, to = 0;
            
            size_t from_pos = edge_str.find("\"from\"");
            if(from_pos != std::string::npos) {
                size_t colon = edge_str.find(":", from_pos);
                size_t comma = edge_str.find(",", colon);
                std::string from_str = edge_str.substr(colon + 1, comma - colon - 1);
                from = std::stoi(from_str);
            }
            
            size_t to_pos = edge_str.find("\"to\"");
            if(to_pos != std::string::npos) {
                size_t colon = edge_str.find(":", to_pos);
                size_t end = edge_str.find_first_of(",}", colon);
                std::string to_str = edge_str.substr(colon + 1, end - colon - 1);
                to = std::stoi(to_str);
            }
            
            g.addEdge(from, to);
            
            pos = close + 1;
        }
    }
    
    Graph final_result = g;
    return final_result;
}

std::string JsonHandler::toJson(const Graph& graph) {
    std::ostringstream oss;
    
    oss << "{\n  \"nodes\": [\n";
    
    const auto& nodes = graph.getNodes();
    for(size_t i = 0; i < nodes.size(); i++) {
        const auto& n = nodes[i];
        oss << "    { \"id\": " << n.id 
            << ", \"name\": \"" << n.name << "\""
            << ", \"x\": " << (int)n.x
            << ", \"y\": " << (int)n.y
            << " }";
        
        if(i < nodes.size() - 1) oss << ",";
        oss << "\n";
    }
    
    oss << "  ],\n  \"edges\": [\n";
    
    const auto& edges = graph.getEdges();
    for(size_t i = 0; i < edges.size(); i++) {
        const auto& e = edges[i];
        oss << "    { \"from\": " << e.from << ", \"to\": " << e.to << " }";
        
        if(i < edges.size() - 1) oss << ",";
        oss << "\n";
    }
    
    oss << "  ]\n}\n";
    
    std::string final_result = oss.str();
    return final_result;
}