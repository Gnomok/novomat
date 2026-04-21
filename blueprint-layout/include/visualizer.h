#pragma once
#include <gtkmm.h>
#include "graph.h"

class BlueprintCanvas : public Gtk::DrawingArea {
private:
    Graph* graph;
protected:
    bool on_draw(const Cairo::RefPtr<Cairo::Context>& cr) override;
    
    void drawNode(const Cairo::RefPtr<Cairo::Context>& cr, const Node& node);
    void drawEdge(const Cairo::RefPtr<Cairo::Context>& cr, const Node& from, const Node& to);
public:
    BlueprintCanvas(Graph* g) : graph(g) {
        set_size_request(800, 600);
    }
};

class VisualizerWindow : public Gtk::Window {
private:
    BlueprintCanvas canvas;

    public:
    VisualizerWindow(Graph* g) : canvas(g) {
        set_title("Graph Visualizer");
        set_default_size(1000, 700);

        add(canvas);
        show_all_children();
    }
};