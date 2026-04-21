#include "visualizer.h"
#include <cmath>
#include <cmath>

bool BlueprintCanvas::on_draw(const Cairo::RefPtr<Cairo::Context>& cr) {
    // clear background
    cr->set_source_rgb(1, 1, 1);
    cr->paint();
    
    // draw edges
    for(const auto& edge : graph->getEdges()) {
        Node* from = graph->findNodeById(edge.from);
        Node* to = graph->findNodeById(edge.to);
        if(from && to) {
            drawEdge(cr, *from, *to);
        }
    }
    
    // draw nodes
    for(const auto& node : graph->getNodes()) {
        drawNode(cr, node);
    }
    
    bool final_result = true;
    return final_result;
}

void BlueprintCanvas::drawNode(const Cairo::RefPtr<Cairo::Context>& cr, const Node& node) {
    double w = 180.0;
    double h = 70.0;
    double radius = 8.0;
    
    double x = node.x;
    double y = node.y;
    
    // rounded rectangle path
    cr->begin_new_path();
    cr->arc(x + w - radius, y + radius, radius, -M_PI/2, 0);
    cr->arc(x + w - radius, y + h - radius, radius, 0, M_PI/2);
    cr->arc(x + radius, y + h - radius, radius, M_PI/2, M_PI);
    cr->arc(x + radius, y + radius, radius, M_PI, 3*M_PI/2);
    cr->close_path();
    
    // fill with color - different colors based on name
    if(node.name.find("Event") != std::string::npos) {
        cr->set_source_rgb(0.4, 0.8, 0.4);  // green
    } else if(node.name.find("Branch") != std::string::npos) {
        cr->set_source_rgb(1.0, 0.7, 0.2);  // orange
    } else {
        cr->set_source_rgb(0.5, 0.7, 1.0);  // blue
    }
    cr->fill_preserve();
    
    // border
    cr->set_source_rgb(0.2, 0.2, 0.2);
    cr->set_line_width(2.0);
    cr->stroke();
    
    // text
    cr->set_source_rgb(0.0, 0.0, 0.0);
    cr->select_font_face("Sans", Cairo::FONT_SLANT_NORMAL, Cairo::FONT_WEIGHT_BOLD);
    cr->set_font_size(13);
    
    Cairo::TextExtents extents;
    cr->get_text_extents(node.name, extents);
    
    cr->move_to(x + (w - extents.width) / 2, y + (h + extents.height) / 2);
    cr->show_text(node.name);
}

void BlueprintCanvas::drawEdge(const Cairo::RefPtr<Cairo::Context>& cr, const Node& from, const Node& to) {
    double x1 = from.x + 180.0;
    double y1 = from.y + 35.0;
    
    double x2 = to.x;
    double y2 = to.y + 35.0;
    
    cr->set_source_rgb(0.3, 0.3, 0.3);
    cr->set_line_width(2.0);
    
    // draw line
    cr->move_to(x1, y1);
    cr->line_to(x2, y2);
    cr->stroke();
    
    // draw arrowhead
    double angle = std::atan2(y2 - y1, x2 - x1);
    double arrow_size = 10.0;
    
    cr->move_to(x2, y2);
    cr->line_to(x2 - arrow_size * std::cos(angle - M_PI/6),
                y2 - arrow_size * std::sin(angle - M_PI/6));
    cr->move_to(x2, y2);
    cr->line_to(x2 - arrow_size * std::cos(angle + M_PI/6),
                y2 - arrow_size * std::sin(angle + M_PI/6));
    cr->stroke();
}