#pragma once
#include <string>
#include "graph.h"

// Simple JSON parser/writer
// For real project would use nlohmann/json or similar

class JsonHandler{
public:
    //load graph from JSON file 
    static Graph loadFromFile(const std::string& filename);

    //save graph to JSON file
    static void saveToFile(const Graph& graph, const std::string& filename);

    //parse JSON string to graph
    static Graph parseJson(const std::string& json_str);

    //convert graph to JSON string
    static std::string toJson(const Graph& graph);
};