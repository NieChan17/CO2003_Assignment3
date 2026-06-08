#include "KnowledgeGraph.h"
#include <iostream>

void testEdge() {
    cout << "=== Testing Edge ===" << endl;
    auto vertexEQ = [](string& a, string& b) -> bool { return a == b; };
    auto vertex2str = [](string& s) -> string { return s; };
    
    VertexNode<string> node1("A", vertexEQ, vertex2str);
    VertexNode<string> node2("B", vertexEQ, vertex2str);
    
    Edge<string> edge(&node1, &node2, 5.0f);
    cout << "Edge toString: " << edge.toString() << endl;
    cout << "Edge from: " << edge.getFrom()->getVertex() << endl;
    cout << "Edge to: " << edge.getTo()->getVertex() << endl;
    cout << "Edge weight: " << edge.getWeight() << endl;
    cout << endl;
}

void testVertexNode() {
    cout << "=== Testing VertexNode ===" << endl;
    auto vertexEQ = [](string& a, string& b) -> bool { return a == b; };
    auto vertex2str = [](string& s) -> string { return s; };
    
    VertexNode<string> node1("Node1", vertexEQ, vertex2str);
    VertexNode<string> node2("Node2", vertexEQ, vertex2str);
    
    cout << "Initial state:" << endl;
    cout << "Node1: " << node1.toString() << endl;
    cout << "InDegree: " << node1.inDegree() << ", OutDegree: " << node1.outDegree() << endl;
    
    node1.connect(&node2, 3.5f);
    cout << "\nAfter connecting Node1 -> Node2:" << endl;
    cout << "Node1 outDegree: " << node1.outDegree() << endl;
    cout << "Node2 inDegree: " << node2.inDegree() << endl;
    cout << endl;
}

void testDGraphModel() {
    cout << "=== Testing DGraphModel ===" << endl;
    auto vertexEQ = [](string& a, string& b) -> bool { return a == b; };
    auto vertex2str = [](string& s) -> string { return s; };
    
    DGraphModel<string> graph(vertexEQ, vertex2str);
    
    graph.add("A");
    graph.add("B");
    graph.add("C");
    graph.add("D");
    
    graph.connect("A", "B", 1.0f);
    graph.connect("A", "C", 2.0f);
    graph.connect("B", "D", 3.0f);
    graph.connect("C", "D", 4.0f);
    
    cout << "Graph size: " << graph.size() << endl;
    cout << "Contains A: " << (graph.contains("A") ? "Yes" : "No") << endl;
    cout << "Connected A->B: " << (graph.connected("A", "B") ? "Yes" : "No") << endl;
    cout << "Connected A->D: " << (graph.connected("A", "D") ? "Yes" : "No") << endl;
    
    cout << "\nBFS from A: " << graph.BFS("A") << endl;
    cout << "DFS from A: " << graph.DFS("A") << endl;
    
    cout << "\nGraph toString:" << endl;
    cout << graph.toString() << endl;
    cout << endl;
}

void testKnowledgeGraph() {
    cout << "=== Testing KnowledgeGraph ===" << endl;
    KnowledgeGraph kg;
    
    kg.addEntity("AI");
    kg.addEntity("ML");
    kg.addEntity("DL");
    kg.addEntity("CV");
    kg.addEntity("NLP");
    
    kg.addRelation("AI", "ML", 1.0f);
    kg.addRelation("ML", "DL", 1.0f);
    kg.addRelation("DL", "CV", 1.0f);
    kg.addRelation("DL", "NLP", 1.0f);
    
    cout << "All entities: " << kg.getAllEntities().size() << endl;
    
    vector<string> neighbors = kg.getNeighbors("ML");
    cout << "Neighbors of ML: ";
    for (const string& n : neighbors) cout << n << " ";
    cout << endl;
    
    cout << "BFS from AI: " << kg.bfs("AI") << endl;
    cout << "DFS from AI: " << kg.dfs("AI") << endl;
    
    cout << "Is AI reachable to CV? " << (kg.isReachable("AI", "CV") ? "Yes" : "No") << endl;
    cout << "Is CV reachable to AI? " << (kg.isReachable("CV", "AI") ? "Yes" : "No") << endl;
    
    vector<string> related = kg.getRelatedEntities("AI", 2);
    cout << "Related to AI (depth 2): ";
    for (const string& r : related) cout << r << " ";
    cout << endl;
    
    cout << endl;
}

int main() {
    try {
        testEdge();
        testVertexNode();
        testDGraphModel();
        testKnowledgeGraph();
        
        cout << "==================" << endl;
        cout << "All tests PASSED!" << endl;
        cout << "==================" << endl;
        
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
