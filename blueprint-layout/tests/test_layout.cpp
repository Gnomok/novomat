#include <regex>
#include <gtest/gtest.h>
#include "graph.h"
#include "layout_algorithm.h"

TEST(LayoutTest, SimpleLinearGraph) {
    Graph g;
    g.addNode(Node(1, "Start", 0, 0));
    g.addNode(Node(2, "Middle", 0, 0));
    g.addNode(Node(3, "End", 0, 0));
    
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    
    LayoutAlgorithm layout(&g);
    layout.applyLayout();
    
    // check that nodes are spread out horizontally
    Node* n1 = g.findNodeById(1);
    Node* n2 = g.findNodeById(2);
    Node* n3 = g.findNodeById(3);
    
    EXPECT_LT(n1->x, n2->x);
    EXPECT_LT(n2->x, n3->x);
    
    // should be in different layers
    EXPECT_EQ(n1->layer, 0);
    EXPECT_EQ(n2->layer, 1);
    EXPECT_EQ(n3->layer, 2);
}

TEST(LayoutTest, BranchingGraph) {
    Graph g;
    g.addNode(Node(1, "Root", 0, 0));
    g.addNode(Node(2, "Child1", 0, 0));
    g.addNode(Node(3, "Child2", 0, 0));
    
    g.addEdge(1, 2);
    g.addEdge(1, 3);
    
    LayoutAlgorithm layout(&g);
    layout.applyLayout();
    
    Node* root = g.findNodeById(1);
    Node* c1 = g.findNodeById(2);
    Node* c2 = g.findNodeById(3);
    
    // children should be in same layer
    EXPECT_EQ(c1->layer, c2->layer);
    
    // children should be after root
    EXPECT_LT(root->x, c1->x);
    EXPECT_LT(root->x, c2->x);
    
    // children should be vertically separated
    EXPECT_NE(c1->y, c2->y);
}

TEST(LayoutTest, NoOverlap) {
    Graph g;
    for(int i = 1; i <= 5; i++) {
        g.addNode(Node(i, "Node" + std::to_string(i), 0, 0));
    }
    
    g.addEdge(1, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 4);
    g.addEdge(3, 5);
    
    LayoutAlgorithm layout(&g);
    layout.applyLayout();
    
    // check no two nodes have identical positions
    const auto& nodes = g.getNodes();
    for(size_t i = 0; i < nodes.size(); i++) {
        for(size_t j = i + 1; j < nodes.size(); j++) {
            bool same_pos = (nodes[i].x == nodes[j].x) && (nodes[i].y == nodes[j].y);
            EXPECT_FALSE(same_pos);
        }
    }
}

TEST(GraphTest, BasicOperations) {
    Graph g;
    
    g.addNode(Node(1, "Test", 10, 20));
    EXPECT_EQ(g.getNodes().size(), 1);
    
    Node* n = g.findNodeById(1);
    EXPECT_NE(n, nullptr);
    EXPECT_EQ(n->name, "Test");
    
    g.addEdge(1, 2);
    EXPECT_EQ(g.getEdges().size(), 1);
    
    auto children = g.getChildren(1);
    EXPECT_EQ(children.size(), 1);
    EXPECT_EQ(children[0], 2);
}

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    int final_result = RUN_ALL_TESTS();
    return final_result;
}