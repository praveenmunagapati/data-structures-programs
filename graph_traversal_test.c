#include <stdio.h>
#include "graph_traversal.c"

int main() {
    int V = 5;
    struct Graph* graph = createGraph(V);
    addEdge(graph, 0, 1);
    addEdge(graph, 0, 4);
    addEdge(graph, 1, 2);
    addEdge(graph, 1, 3);
    addEdge(graph, 1, 4);
    addEdge(graph, 2, 3);
    addEdge(graph, 3, 4);
    printGraph(graph);

    printf("Test: BFS from vertex 0\n");
    BFS(graph, 0);
    printf("Test: DFS (Recursive) from vertex 0\n");
    DFS(graph, 0);
    printf("Test: DFS (Non-Recursive) from vertex 0\n");
    DFSNonRecursive(graph, 0);

    freeGraph(graph);
    return 0;
} 