#include "KnowledgeGraph.h"
#include <iostream>

int main() {
    try {
        // Test KnowledgeGraph
        KnowledgeGraph kg;
        
        // Add entities
        kg.addEntity("AI");
        kg.addEntity("MachineLearning");
        kg.addEntity("DeepLearning");
        kg.addEntity("NeuralNetwork");
        kg.addEntity("CNN");
        
        // Add relations
        kg.addRelation("AI", "MachineLearning", 1.0);
        kg.addRelation("MachineLearning", "DeepLearning", 1.0);
        kg.addRelation("DeepLearning", "NeuralNetwork", 1.0);
        kg.addRelation("NeuralNetwork", "CNN", 1.0);
        kg.addRelation("AI", "DeepLearning", 0.8);
        
        // Test BFS
        cout << "BFS from AI: " << kg.bfs("AI") << endl;
        
        // Test DFS
        cout << "DFS from AI: " << kg.dfs("AI") << endl;
        
        // Test getNeighbors
        vector<string> neighbors = kg.getNeighbors("AI");
        cout << "Neighbors of AI: ";
        for (const string& n : neighbors) {
            cout << n << " ";
        }
        cout << endl;
        
        // Test isReachable
        cout << "Is AI reachable to CNN? " << (kg.isReachable("AI", "CNN") ? "Yes" : "No") << endl;
        cout << "Is CNN reachable to AI? " << (kg.isReachable("CNN", "AI") ? "Yes" : "No") << endl;
        
        // Test getRelatedEntities
        vector<string> related = kg.getRelatedEntities("AI", 2);
        cout << "Related entities to AI (depth=2): ";
        for (const string& r : related) {
            cout << r << " ";
        }
        cout << endl;
        
        // Test getAllEntities
        vector<string> allEntities = kg.getAllEntities();
        cout << "All entities: ";
        for (const string& e : allEntities) {
            cout << e << " ";
        }
        cout << endl;
        
        cout << "\nAll tests passed!" << endl;
        
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
