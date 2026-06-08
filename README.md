# Directed Graph and Knowledge Graph Model (C++17)

A modular, generic, and template-based implementation of a Directed Graph Model (`DGraphModel`) and a high-level `KnowledgeGraph` engine designed for managing entities and relationships.

---

## 📂 Project Directory Structure

- 📌 **`KnowledgeGraph.h`** & **`KnowledgeGraph.cpp`**: Core graph templates (`Edge`, `VertexNode`, `DGraphModel`) and the specialized `KnowledgeGraph` class implementations.
- 📌 **`main.h`**: Custom exception definitions for graph models and knowledge graph operations (e.g., node/edge not found, entity duplicate).
- 📌 **`utils.h`**: A basic 3D point geometry class (`Point`) representing coordinates in an Oxyz space.
- 📌 **`main.cpp`**: Entry point stub for student testing and prototyping.
- 📌 **`test_comprehensive.cpp`** (and other `test_*.cpp` files): Test suites containing comprehensive verification for nodes, edges, graph operations, search traversals, and knowledge graph queries.

---

## 🛠️ Core Components & Architecture

### 1. Templated Graph Layer (`DGraphModel<T>`)
The project implements a general-purpose directed graph structure using **Adjacency Lists**:
- **`Edge<T>`**: Models a weighted directed edge from one vertex to another. Keeps track of source (`from`), destination (`to`), and weight (`weight`).
- **`VertexNode<T>`**: Represents a vertex encapsulating a generic value of type `T`. It tracks its own in-degree, out-degree, and a list of outgoing edges (`adList`).
- **`DGraphModel<T>`**: The model that encapsulates the complete graph structure.
  - Supports node insertion (`add`), check presence (`contains`), edge weight queries, and connecting/disconnecting vertices.
  - Keeps track of all edges in their creation order (`edgeList`) for predictable visualization and serialization (`toString`).
  - Supports standard traversal algorithms: **Breadth-First Search (BFS)** and **Depth-First Search (DFS)** starting from any given node.

### 2. Domain Application Layer (`KnowledgeGraph`)
An abstraction built on top of `DGraphModel<std::string>` to model entities as nodes and semantic relationships as directed weighted edges.
- **Entity Management**: Add string entities (`addEntity`) and establish relations (`addRelation`) with customized weights.
- **Adjacency Queries**: Retrieve neighboring entities (`getNeighbors`) and retrieve all entities (`getAllEntities`).
- **Traversal & Search**:
  - `bfs(string start)` / `dfs(string start)`: Walk the semantic graph starting from a specified entity.
  - `isReachable(string from, string to)`: Determines if there is a path from a source entity to a target entity using BFS.
- **Advanced Graph Analytics**:
  - `getRelatedEntities(string entity, int depth)`: Finds all entities reachable within a specified depth limit using depth-aware BFS.
  - `findCommonAncestors(string entity1, string entity2)`: Finds all common ancestor nodes that have directed paths to both `entity1` and `entity2`.

---

## ⚙️ Compilation & Execution

This project is built under **C++17** and is fully compatible with the **MSYS2 / MSYS64 (`ucrt64`)** environment using `g++`.

### 1. Compile the Main Stub
```bash
g++ -std=c++17 -o main.exe main.cpp KnowledgeGraph.cpp
./main.exe
```

### 2. Compile and Run the Comprehensive Test Suite
```bash
g++ -std=c++17 -o test_comprehensive.exe test_comprehensive.cpp KnowledgeGraph.cpp
./test_comprehensive.exe
```

### 3. Execution Output Sample (Comprehensive Test)
Running the comprehensive tests validates edge instantiations, node connection degrees, BFS/DFS traversal order, and high-level knowledge graph ancestor/reachability properties:
```text
=== Testing Edge ===
Edge toString: (A, B, 5.000000)
Edge from: A
Edge to: B
Edge weight: 5

=== Testing VertexNode ===
Initial state:
Node1: (Node1, 0, 0)
InDegree: 0, OutDegree: 0

After connecting Node1 -> Node2:
Node1 outDegree: 1
Node2 inDegree: 1

=== Testing DGraphModel ===
Graph size: 4
Contains A: Yes
Connected A->B: Yes
Connected A->D: No

BFS from A: A, B, C, D
DFS from A: A, B, D, C

Graph toString:
[(A, 0, 2, [(A, B, 1.000000), (A, C, 2.000000)]), (B, 1, 1, [(A, B, 1.000000), (B, D, 3.000000)]), (C, 1, 1, [(A, C, 2.000000), (C, D, 4.000000)]), (D, 2, 0, [(B, D, 3.000000), (C, D, 4.000000)])]

=== Testing KnowledgeGraph ===
All entities: 5
Neighbors of ML: DL 
BFS from AI: AI, ML, DL, CV, NLP
DFS from AI: AI, ML, DL, CV, NLP
Is AI reachable to CV? Yes
Is CV reachable to AI? No
Related to AI (depth 2): ML DL 

==================
All tests PASSED!
==================
```

---

## ⚠️ Robustness & Error Handling
Standard error conditions throw logical exceptions defined in `main.h`:
- `VertexNotFoundException`: Thrown if a requested vertex node does not exist in the graph.
- `EdgeNotFoundException`: Thrown if an expected edge between two nodes is not present.
- `EntityExistsException`: Thrown when trying to insert an entity that already exists.
- `EntityNotFoundException`: Thrown when querying or relating entities not registered in the Knowledge Graph.
