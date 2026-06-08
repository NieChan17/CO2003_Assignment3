#include "KnowledgeGraph.h"
#include <iostream>

int main() {
    try {
        // Test DGraphModel toString format
        auto vertexEQ = [](string& a, string& b) -> bool { return a == b; };
        auto vertex2str = [](string& s) -> string { return s; };
        
        DGraphModel<string> graph(vertexEQ, vertex2str);
        
        graph.add("A");
        graph.add("B");
        graph.add("C");
        
        graph.connect("A", "B", 2.5f);
        graph.connect("B", "C", 3.0f);
        graph.connect("A", "C", 1.0f);
        
        cout << "DGraphModel toString:" << endl;
        cout << graph.toString() << endl << endl;
        
        // Test BFS
        cout << "BFS from A:" << endl;
        cout << graph.BFS("A") << endl << endl;
        
        // Test DFS
        cout << "DFS from A:" << endl;
        cout << graph.DFS("A") << endl << endl;
        
        // Test getOutwardEdgePointers
        cout << "Testing getOutwardEdgePointers:" << endl;
        vector<Edge<string>*> edges = graph.getOutwardEdgePointers("A");
        cout << "Vertex A has " << edges.size() << " outward edges:" << endl;
        for (Edge<string>* edge : edges) {
            cout << "  " << edge->toString() << endl;
        }
        
        cout << "\nAll tests passed!" << endl;
        
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
