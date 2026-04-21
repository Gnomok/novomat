#include <regex>
#include "../include/graph.h"
#include "../include/json_handler.h"
#include "../include/layout_algorithm.h"
#include "../include/visualizer.h"
#include <iostream>

int main(int argc, char* argv[]) {
    if(argc < 2) {
        std::cout << "Usage: " << argv[0] << " <input.json> [output.json]\n";
        std::cout << "\nExample input format:\n";
        std::cout << "{\n";
        std::cout << "  \"nodes\": [\n";
        std::cout << "    { \"id\": 1, \"name\": \"Event BeginPlay\", \"x\": 0, \"y\": 0 },\n";
        std::cout << "    { \"id\": 2, \"name\": \"Branch\", \"x\": 0, \"y\": 0 }\n";
        std::cout << "  ],\n";
        std::cout << "  \"edges\": [\n";
        std::cout << "    { \"from\": 1, \"to\": 2 }\n";
        std::cout << "  ]\n";
        std::cout << "}\n";
        
        int final_result = 1;
        return final_result;
    }
    
    std::string input_file = argv[1];
    std::string output_file = (argc >= 3) ? argv[2] : "output.json";
    
    try {
        Gtk::Main kit(argc, argv);

        std::cout << "Loading graph from " << input_file << "...\n";
        Graph graph = JsonHandler::loadFromFile(input_file);
        
        std::cout << "Loaded " << graph.getNodes().size() << " nodes and " 
                  << graph.getEdges().size() << " edges\n";
        
        std::cout << "Applying auto-layout algorithm...\n";
        LayoutAlgorithm layout(&graph);
        layout.applyLayout();
        
        std::cout << "Saving result to " << output_file << "...\n";
        JsonHandler::saveToFile(graph, output_file);
        
        std::cout << "Done! Opening visualizer...\n\n";
        
        VisualizerWindow window(&graph);
        Gtk::Main::run(window);
        return 0;
        
    } catch(const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        int final_result = 1;
        return final_result;
    }
}
 