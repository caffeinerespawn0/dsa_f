#include <iostream>
using namespace std;

const int V = 5;

// 1. Add 'weight' and a constructor to Node
struct Node {
    int vertex;
    int weight;   // Added weight member
    Node* next;

    // Constructor to initialize all members cleanly
    Node(int v, int w) {
        vertex = v;
        weight = w;
        next = NULL;
    }
};

Node* adj[V];

// Initialize graph
void initialGraph() {
    for (int i = 0; i < V; i++) {
        adj[i] = NULL;
    }
}

// 2. Accept weight 'w' in addNeighbour
void addNeighbour(int u, int v, int w) {
    // Uses the constructor instead of 3 separate assignment lines
    Node* newNode = new Node(v, w); 

    if (adj[u] == NULL) {
        adj[u] = newNode;
    } else {
        Node* temp = adj[u];
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

// 3. Accept weight 'w' in addEdge and pass it to both directions
void addEdge(int u, int v, int w) {
    addNeighbour(u, v, w);
    addNeighbour(v, u, w); // Remove this line if the graph is directed
}

// Optional helper to verify your weights are stored properly
void printGraph() {
    for (int i = 0; i < V; i++) {
        cout << "Vertex " << i << ":";
        Node* temp = adj[i];
        while (temp != NULL) {
            cout << " -> (" << temp->vertex << ", w:" << temp->weight << ")";
            temp = temp->next;
        }
        cout << endl;
    }
}

int main() {
    initialGraph();

    addEdge(0, 1, 10); // Edge between 0 and 1 with weight 10
    addEdge(0, 4, 20); // Edge between 0 and 4 with weight 20
    addEdge(1, 2, 30);

    printGraph();
    return 0;
}