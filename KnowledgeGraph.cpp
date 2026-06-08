#include "KnowledgeGraph.h"
#include <iomanip>

// =============================================================================
// Class Edge Implementation
// =============================================================================

template <class T>
Edge<T>::Edge(VertexNode<T>* from, VertexNode<T>* to, float weight) {
    this->from = from;
    this->to = to;
    this->weight = weight;
}

template <class T>
bool Edge<T>::equals(Edge<T>* edge) {
    if (edge == nullptr) return false;
    return (this->from == edge->from && this->to == edge->to);
}

template <class T>
bool Edge<T>::edgeEQ(Edge<T>*& edge1, Edge<T>*& edge2) {
    if (edge1 == nullptr || edge2 == nullptr) return false;
    return edge1->equals(edge2);
}

template <class T>
string Edge<T>::toString() {
    stringstream ss;
    ss << "("
       << (from->vertex2str != nullptr ? from->vertex2str(from->vertex) : "?")
       << ", "
       << (to->vertex2str != nullptr ? to->vertex2str(to->vertex) : "?")
       << ", ";
    ss << std::fixed << std::setprecision(6) << weight;
    /*  // Format weight với 6 chữ số thập phân
    int integerPart = (int)weight;
    float fractionalPart = weight - integerPart;
    if (fractionalPart < 0) fractionalPart = -fractionalPart;
    
    ss << integerPart << ".";
    
    for (int i = 0; i < 6; i++) {
        fractionalPart *= 10;
        int digit = (int)fractionalPart;
        ss << digit;
        fractionalPart -= digit;
    } */
    ss << ")";
    return ss.str();
}

template <class T>
VertexNode<T>* Edge<T>::getFrom() const {
    return from;
}

template <class T>
VertexNode<T>* Edge<T>::getTo() const {
    return to;
}

template <class T>
float Edge<T>::getWeight() const {
    return weight;
}


// =============================================================================
// Class VertexNode Implementation
// =============================================================================

template <class T>
VertexNode<T>::VertexNode(T vertex, bool (*vertexEQ)(T&, T&), string (*vertex2str)(T&)) {
    this->vertex = vertex;
    this->vertexEQ = vertexEQ;
    this->vertex2str = vertex2str;
    this->inDegree_ = 0;
    this->outDegree_ = 0;
}

template <class T>
void VertexNode<T>::connect(VertexNode<T>* to, float weight) {
    if (to == nullptr) return;
    
    // Check if edge already exists
    for (Edge<T>* edge : adList) {
        if (edge->to == to) {
            edge->weight = weight; // Update weight if edge exists
            return;
        }
    }
    
    // Create new edge
    Edge<T>* newEdge = new Edge<T>(this, to, weight);
    adList.push_back(newEdge);
    this->outDegree_++;
    to->inDegree_++;
}

template <class T>
T& VertexNode<T>::getVertex() {
    return vertex;
}

template <class T>
Edge<T>* VertexNode<T>::getEdge(VertexNode<T>* to) {
    for (Edge<T>* edge : adList) {
        if (edge->to == to) {
            return edge;
        }
    }
    return nullptr;
}

template <class T>
bool VertexNode<T>::equals(VertexNode<T>* node) {
    if (node == nullptr) return false;
    if (this->vertexEQ != nullptr) {
        return this->vertexEQ(this->vertex, node->vertex);
    }
    return this->vertex == node->vertex;
}

template <class T>
void VertexNode<T>::removeTo(VertexNode<T>* to) {
    for (auto it = adList.begin(); it != adList.end(); ++it) {
        if ((*it)->to == to) {
            delete (*it);
            adList.erase(it);
            this->outDegree_--;
            to->inDegree_--;
            return;
        }
    }
}

template <class T>
int VertexNode<T>::inDegree() {
    return inDegree_;
}

template <class T>
int VertexNode<T>::outDegree() {
    return outDegree_;
}

template <class T>
string VertexNode<T>::toString() {
    stringstream ss;
    ss << "("
       << (vertex2str != nullptr ? vertex2str(vertex) : "?")
       << ", " << inDegree_
       << ", " << outDegree_
       << ")";
    return ss.str();
}

// =============================================================================
// Class DGraphModel Implementation
// =============================================================================

template <class T>
DGraphModel<T>::DGraphModel(bool (*vertexEQ)(T&, T&), string (*vertex2str)(T&)) {
    this->vertexEQ = vertexEQ;
    this->vertex2str = vertex2str;
}

template <class T>
DGraphModel<T>::~DGraphModel() {
    for (VertexNode<T>* node : nodeList) {
        for (Edge<T>* edge : node->adList) {
            delete edge;
        }
        node->adList.clear();
        delete node;
    }
    nodeList.clear();
    edgeList.clear();
}

template <class T>
VertexNode<T>* DGraphModel<T>::getVertexNode(T& vertex) {
    for (VertexNode<T>* node : nodeList) {
        if (vertexEQ != nullptr) {
            if (vertexEQ(node->vertex, vertex)) {
                return node;
            }
        } else {
            if (node->vertex == vertex) {
                return node;
            }
        }
    }
    return nullptr;
}

template <class T>
string DGraphModel<T>::vertex2Str(VertexNode<T>& node) {
    if (vertex2str != nullptr) {
        return vertex2str(node.vertex);
    }
    return "?";
}

template <class T>
string DGraphModel<T>::edge2Str(Edge<T>& edge) {
    return edge.toString();
}

template <class T>
void DGraphModel<T>::add(T vertex) {
    if (contains(vertex)) {
        return; // Vertex already exists
    }
    VertexNode<T>* newNode = new VertexNode<T>(vertex, vertexEQ, vertex2str);
    nodeList.push_back(newNode);
}

template <class T>
bool DGraphModel<T>::contains(T vertex) {
    return getVertexNode(vertex) != nullptr;
}

template <class T>
float DGraphModel<T>::weight(T from, T to) {
    VertexNode<T>* fromNode = getVertexNode(from);
    VertexNode<T>* toNode = getVertexNode(to);
    
    if (fromNode == nullptr || toNode == nullptr) {
        throw VertexNotFoundException();
    }
    
    Edge<T>* edge = fromNode->getEdge(toNode);
    if (edge == nullptr) {
        throw EdgeNotFoundException();
    }
    
    return edge->weight;
}

template <class T>
vector<Edge<T>*> DGraphModel<T>::getOutwardEdges(T from) {
    VertexNode<T>* fromNode = getVertexNode(from);
    
    if (fromNode == nullptr) {
        throw VertexNotFoundException();
    }
    
    return fromNode->adList;
}

template <class T>
void DGraphModel<T>::connect(T from, T to, float weight) {
    VertexNode<T>* fromNode = getVertexNode(from);
    VertexNode<T>* toNode = getVertexNode(to);
    
    if (fromNode == nullptr || toNode == nullptr) {
        throw VertexNotFoundException();
    }
    
    // Check if edge already exists
    Edge<T>* existingEdge = fromNode->getEdge(toNode);
    if (existingEdge != nullptr) {
        // Update weight of existing edge
        existingEdge->weight = weight;
        return;
    }
    
    // Connect and get the new edge
    fromNode->connect(toNode, weight);
    
    // Find the newly created edge and add to edgeList
    Edge<T>* newEdge = fromNode->getEdge(toNode);
    if (newEdge != nullptr) {
        edgeList.push_back(newEdge);
    }
}

template <class T>
void DGraphModel<T>::disconnect(T from, T to) {
    VertexNode<T>* fromNode = getVertexNode(from);
    VertexNode<T>* toNode = getVertexNode(to);
    
    if (fromNode == nullptr || toNode == nullptr) {
        throw VertexNotFoundException();
    }
    
    // Find and remove edge from edgeList
    Edge<T>* edgeToRemove = fromNode->getEdge(toNode);
    if (edgeToRemove != nullptr) {
        for (auto it = edgeList.begin(); it != edgeList.end(); ++it) {
            if (*it == edgeToRemove) {
                edgeList.erase(it);
                break;
            }
        }
    }
    
    fromNode->removeTo(toNode);
}

template <class T>
bool DGraphModel<T>::connected(T from, T to) {
    VertexNode<T>* fromNode = getVertexNode(from);
    VertexNode<T>* toNode = getVertexNode(to);
    
    if (fromNode == nullptr || toNode == nullptr) {
        return false;
    }
    
    return fromNode->getEdge(toNode) != nullptr;
}

template <class T>
int DGraphModel<T>::size() {
    return nodeList.size();
}

template <class T>
bool DGraphModel<T>::empty() {
    return nodeList.empty();
}

template <class T>
void DGraphModel<T>::clear() {
    for (VertexNode<T>* node : nodeList) {
        for (Edge<T>* edge : node->adList) {
            delete edge;
        }
        node->adList.clear();
        delete node;
    }
    nodeList.clear();
    edgeList.clear();
}

template <class T>
int DGraphModel<T>::inDegree(T vertex) {
    VertexNode<T>* node = getVertexNode(vertex);
    if (node == nullptr) {
        throw VertexNotFoundException();
    }
    return node->inDegree();
}

template <class T>
int DGraphModel<T>::outDegree(T vertex) {
    VertexNode<T>* node = getVertexNode(vertex);
    if (node == nullptr) {
        throw VertexNotFoundException();
    }
    return node->outDegree();
}

template <class T>
vector<T> DGraphModel<T>::vertices() {
    vector<T> result;
    for (VertexNode<T>* node : nodeList) {
        result.push_back(node->vertex);
    }
    return result;
}

template <class T>
string DGraphModel<T>::toString() {
    stringstream ss;
    ss << "[";
    
    for (size_t i = 0; i < nodeList.size(); i++) {
        if (i > 0) ss << ", ";
        
        VertexNode<T>* node = nodeList[i];
        ss << "("
           << (vertex2str != nullptr ? vertex2str(node->vertex) : "?")
           << ", " << node->inDegree_
           << ", " << node->outDegree_
           << ", [";
        
        // Collect edges related to this vertex in the order they were created (from edgeList)
        vector<Edge<T>*> relatedEdges;
        for (Edge<T>* edge : edgeList) {
            if (edge->getFrom() == node || edge->getTo() == node) {
                relatedEdges.push_back(edge);
            }
        }
        
        // Print related edges
        for (size_t j = 0; j < relatedEdges.size(); j++) {
            if (j > 0) ss << ", ";
            ss << relatedEdges[j]->toString();
        }
        
        ss << "])";
    }
    
    ss << "]";
    return ss.str();
}

template <class T>
string DGraphModel<T>::BFS(T start) {
    VertexNode<T>* startNode = getVertexNode(start);
    if (startNode == nullptr) {
        throw VertexNotFoundException();
    }
    
    vector<VertexNode<T>*> visited;
    vector<VertexNode<T>*> queue;
    stringstream ss;
    
    queue.push_back(startNode);
    visited.push_back(startNode);
    
    bool first = true;
    while (!queue.empty()) {
        VertexNode<T>* current = queue[0];
        queue.erase(queue.begin());
        
        if (!first) ss << ", ";
        first = false;
        
        if (vertex2str != nullptr) {
            ss << vertex2str(current->vertex);
        } else {
            ss << current->vertex;
        }
        
        for (Edge<T>* edge : current->adList) {
            VertexNode<T>* neighbor = edge->getTo();
            bool isVisited = false;
            for (VertexNode<T>* v : visited) {
                if (v == neighbor) {
                    isVisited = true;
                    break;
                }
            }
            
            if (!isVisited) {
                visited.push_back(neighbor);
                queue.push_back(neighbor);
            }
        }
    }
    
    return ss.str();
}

template <class T>
string DGraphModel<T>::DFS(T start) {
    VertexNode<T>* startNode = getVertexNode(start);
    if (startNode == nullptr) {
        throw VertexNotFoundException();
    }
    
    vector<VertexNode<T>*> visited;
    stringstream ss;
    bool first = true;
    
    // Helper lambda for DFS recursion
    auto dfsHelper = [&](auto& self, VertexNode<T>* node) -> void {
        visited.push_back(node);
        
        if (!first) ss << ", ";
        first = false;
        
        if (vertex2str != nullptr) {
            ss << vertex2str(node->vertex);
        } else {
            ss << node->vertex;
        }
        
        for (Edge<T>* edge : node->adList) {
            VertexNode<T>* neighbor = edge->getTo();
            bool isVisited = false;
            for (VertexNode<T>* v : visited) {
                if (v == neighbor) {
                    isVisited = true;
                    break;
                }
            }
            
            if (!isVisited) {
                self(self, neighbor);
            }
        }
    };
    
    dfsHelper(dfsHelper, startNode);
    
    return ss.str();
}

// =============================================================================
// Class KnowledgeGraph Implementation
// =============================================================================

KnowledgeGraph::KnowledgeGraph() {
    // Initialize with default comparator for strings
    graph = DGraphModel<string>(
        [](string& a, string& b) -> bool { return a == b; },
        [](string& s) -> string { return s; }
    );
}

void KnowledgeGraph::addEntity(string entity) {
    if (graph.contains(entity)) {
        throw EntityExistsException();
    }
    graph.add(entity);
    entities.push_back(entity);
}

void KnowledgeGraph::addRelation(string from, string to, float weight) {
    if (!graph.contains(from) || !graph.contains(to)) {
        throw EntityNotFoundException();
    }
    graph.connect(from, to, weight);
}

vector<string> KnowledgeGraph::getAllEntities() {
    return entities;
}

vector<string> KnowledgeGraph::getNeighbors(string entity) {
    if (!graph.contains(entity)) {
        throw EntityNotFoundException();
    }
    vector<Edge<string>*> edges = graph.getOutwardEdges(entity);
    vector<string> neighbors;
    for (Edge<string>* edge : edges) {
        neighbors.push_back(edge->getTo()->getVertex());
    }
    return neighbors;
}

string KnowledgeGraph::bfs(string start) {
    if (!graph.contains(start)) {
        throw EntityNotFoundException();
    }
    return graph.BFS(start);
}

string KnowledgeGraph::dfs(string start) {
    if (!graph.contains(start)) {
        throw EntityNotFoundException();
    }
    return graph.DFS(start);
}

bool KnowledgeGraph::isReachable(string from, string to) {
    if (!graph.contains(from) || !graph.contains(to)) {
        return false;
    }
    
    if (from == to) {
        return true;
    }
    
    // BFS to check reachability
    vector<string> visited;
    vector<string> queue;
    
    queue.push_back(from);
    visited.push_back(from);
    
    while (!queue.empty()) {
        string current = queue[0];
        queue.erase(queue.begin());
        
        vector<Edge<string>*> edges = graph.getOutwardEdges(current);
        for (Edge<string>* edge : edges) {
            string neighbor = edge->getTo()->getVertex();
            if (neighbor == to) {
                return true;
            }
            
            bool isVisited = false;
            for (const string& v : visited) {
                if (v == neighbor) {
                    isVisited = true;
                    break;
                }
            }
            
            if (!isVisited) {
                visited.push_back(neighbor);
                queue.push_back(neighbor);
            }
        }
    }
    
    return false;
}

string KnowledgeGraph::toString() {
    return graph.toString();
}

vector<string> KnowledgeGraph::getRelatedEntities(string entity, int depth) {
    if (!graph.contains(entity)) {
        throw EntityNotFoundException();
    }
    
    if (depth <= 0) {
        return vector<string>();
    }
    
    vector<string> result;
    vector<string> visited;
    vector<pair<string, int>> queue; // pair of (entity, current_depth)
    
    queue.push_back({entity, 0});
    visited.push_back(entity);
    
    while (!queue.empty()) {
        string current = queue[0].first;
        int currentDepth = queue[0].second;
        queue.erase(queue.begin());
        
        if (currentDepth >= depth) {
            continue;
        }
        
        vector<Edge<string>*> edges = graph.getOutwardEdges(current);
        for (Edge<string>* edge : edges) {
            string neighbor = edge->getTo()->getVertex();
            bool isVisited = false;
            for (const string& v : visited) {
                if (v == neighbor) {
                    isVisited = true;
                    break;
                }
            }
            
            if (!isVisited) {
                visited.push_back(neighbor);
                result.push_back(neighbor);
                queue.push_back({neighbor, currentDepth + 1});
            }
        }
    }
    
    return result;
}

string KnowledgeGraph::findCommonAncestors(string entity1, string entity2) {
    if (!graph.contains(entity1) || !graph.contains(entity2)) {
        throw EntityNotFoundException();
    }
    
    // Find all ancestors of entity1
    vector<string> ancestors1;
    for (const string& entity : entities) {
        if (isReachable(entity, entity1)) {
            ancestors1.push_back(entity);
        }
    }
    
    // Find all ancestors of entity2
    vector<string> ancestors2;
    for (const string& entity : entities) {
        if (isReachable(entity, entity2)) {
            ancestors2.push_back(entity);
        }
    }
    
    // Find common ancestors
    vector<string> commonAncestors;
    for (const string& a1 : ancestors1) {
        for (const string& a2 : ancestors2) {
            if (a1 == a2) {
                bool alreadyAdded = false;
                for (const string& ca : commonAncestors) {
                    if (ca == a1) {
                        alreadyAdded = true;
                        break;
                    }
                }
                if (!alreadyAdded) {
                    commonAncestors.push_back(a1);
                }
                break;
            }
        }
    }
    
    // Format output
    stringstream ss;
    for (size_t i = 0; i < commonAncestors.size(); i++) {
        if (i > 0) ss << ",";
        ss << commonAncestors[i];
    }
    
    return ss.str();
}



// =============================================================================
// Explicit Template Instantiation
// =============================================================================

template class Edge<string>;
template class Edge<int>;
template class Edge<float>;
template class Edge<char>;

template class VertexNode<string>;
template class VertexNode<int>;
template class VertexNode<float>;
template class VertexNode<char>;

template class DGraphModel<string>;
template class DGraphModel<int>;
template class DGraphModel<float>;
template class DGraphModel<char>;