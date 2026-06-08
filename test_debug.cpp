#include "KnowledgeGraph.h"
#include <iostream>

int main() {
    auto vertexEQ = [](string& a, string& b) -> bool { return a == b; };
    auto vertex2str = [](string& s) -> string { return s; };

    DGraphModel<string> graph(vertexEQ, vertex2str);

    graph.add("A");
    graph.add("B");
    graph.add("C");

    cout << "Adding edges in order:" << endl;
    cout << "1. A -> B (2.5)" << endl;
    graph.connect("A", "B", 2.5f);
    
    cout << "2. B -> C (3.0)" << endl;
    graph.connect("B", "C", 3.0f);
    
    cout << "3. A -> C (1.0)" << endl;
    graph.connect("A", "C", 1.0f);
    
    cout << "\nGraph toString:" << endl;
    cout << graph.toString() << endl;
    
    return 0;
}
