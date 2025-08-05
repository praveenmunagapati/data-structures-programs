#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100

// Structure for adjacency list node
struct AdjListNode {
    int dest;
    struct AdjListNode* next;
};

// Structure for adjacency list
struct AdjList {
    struct AdjListNode* head;
};

// Structure for graph
struct Graph {
    int V;
    struct AdjList* array;
};

// Queue for BFS
struct Queue {
    int items[MAX_VERTICES];
    int front, rear;
};

// Stack for DFS
struct Stack {
    int items[MAX_VERTICES];
    int top;
};

// Function to create a new adjacency list node
struct AdjListNode* newAdjListNode(int dest) {
    struct AdjListNode* newNode = (struct AdjListNode*)malloc(sizeof(struct AdjListNode));
    newNode->dest = dest;
    newNode->next = NULL;
    return newNode;
}

// Function to create a graph with V vertices
struct Graph* createGraph(int V) {
    struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
    graph->V = V;
    graph->array = (struct AdjList*)malloc(V * sizeof(struct AdjList));
    for (int i = 0; i < V; ++i)
        graph->array[i].head = NULL;
    return graph;
}

// Function to add an edge to an undirected graph
void addEdge(struct Graph* graph, int src, int dest) {
    struct AdjListNode* newNode = newAdjListNode(dest);
    newNode->next = graph->array[src].head;
    graph->array[src].head = newNode;
    // For undirected graph
    newNode = newAdjListNode(src);
    newNode->next = graph->array[dest].head;
    graph->array[dest].head = newNode;
}

// Queue functions for BFS
struct Queue* createQueue() {
    struct Queue* q = (struct Queue*)malloc(sizeof(struct Queue));
    q->front = 0;
    q->rear = -1;
    return q;
}

int isQueueEmpty(struct Queue* q) {
    return q->rear < q->front;
}

void enqueue(struct Queue* q, int value) {
    q->items[++q->rear] = value;
}

int dequeue(struct Queue* q) {
    return q->items[q->front++];
}

// Stack functions for DFS
struct Stack* createStack() {
    struct Stack* s = (struct Stack*)malloc(sizeof(struct Stack));
    s->top = -1;
    return s;
}

int isStackEmpty(struct Stack* s) {
    return s->top == -1;
}

void push(struct Stack* s, int value) {
    s->items[++s->top] = value;
}

int pop(struct Stack* s) {
    return s->items[s->top--];
}

// BFS traversal
void BFS(struct Graph* graph, int startVertex) {
    int visited[MAX_VERTICES] = {0};
    struct Queue* queue = createQueue();
    printf("BFS Traversal starting from vertex %d: ", startVertex);
    visited[startVertex] = 1;
    enqueue(queue, startVertex);
    while (!isQueueEmpty(queue)) {
        int currVertex = dequeue(queue);
        printf("%d ", currVertex);
        struct AdjListNode* temp = graph->array[currVertex].head;
        while (temp) {
            int adjVertex = temp->dest;
            if (!visited[adjVertex]) {
                visited[adjVertex] = 1;
                enqueue(queue, adjVertex);
            }
            temp = temp->next;
        }
    }
    printf("\n");
    free(queue);
}

// Recursive DFS
void DFSUtil(struct Graph* graph, int v, int visited[]) {
    visited[v] = 1;
    printf("%d ", v);
    struct AdjListNode* temp = graph->array[v].head;
    while (temp) {
        int adjVertex = temp->dest;
        if (!visited[adjVertex]) {
            DFSUtil(graph, adjVertex, visited);
        }
        temp = temp->next;
    }
}

void DFS(struct Graph* graph, int startVertex) {
    int visited[MAX_VERTICES] = {0};
    printf("DFS (Recursive) Traversal starting from vertex %d: ", startVertex);
    DFSUtil(graph, startVertex, visited);
    printf("\n");
}

// Non-recursive DFS
void DFSNonRecursive(struct Graph* graph, int startVertex) {
    int visited[MAX_VERTICES] = {0};
    struct Stack* stack = createStack();
    printf("DFS (Non-Recursive) Traversal starting from vertex %d: ", startVertex);
    push(stack, startVertex);
    while (!isStackEmpty(stack)) {
        int currVertex = pop(stack);
        if (!visited[currVertex]) {
            printf("%d ", currVertex);
            visited[currVertex] = 1;
        }
        struct AdjListNode* temp = graph->array[currVertex].head;
        while (temp) {
            int adjVertex = temp->dest;
            if (!visited[adjVertex]) {
                push(stack, adjVertex);
            }
            temp = temp->next;
        }
    }
    printf("\n");
    free(stack);
}

// Function to print the adjacency list
void printGraph(struct Graph* graph) {
    printf("Adjacency List of Graph:\n");
    for (int v = 0; v < graph->V; ++v) {
        struct AdjListNode* temp = graph->array[v].head;
        printf("%d: ", v);
        while (temp) {
            printf("%d -> ", temp->dest);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

// Free graph memory
void freeGraph(struct Graph* graph) {
    for (int v = 0; v < graph->V; ++v) {
        struct AdjListNode* temp = graph->array[v].head;
        while (temp) {
            struct AdjListNode* next = temp->next;
            free(temp);
            temp = next;
        }
    }
    free(graph->array);
    free(graph);
}

int main() {
    int V, E, src, dest, startVertex, choice;
    struct Graph* graph = NULL;
    printf("=== Graph Traversal Methods ===\n");
    printf("Enter number of vertices: ");
    scanf("%d", &V);
    graph = createGraph(V);
    printf("Enter number of edges: ");
    scanf("%d", &E);
    for (int i = 0; i < E; i++) {
        printf("Enter edge %d (src dest): ", i + 1);
        scanf("%d %d", &src, &dest);
        addEdge(graph, src, dest);
    }
    printGraph(graph);
    do {
        printf("\n1. BFS Traversal\n");
        printf("2. DFS Traversal (Recursive)\n");
        printf("3. DFS Traversal (Non-Recursive)\n");
        printf("4. Print Graph\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter start vertex for BFS: ");
                scanf("%d", &startVertex);
                BFS(graph, startVertex);
                break;
            case 2:
                printf("Enter start vertex for DFS (Recursive): ");
                scanf("%d", &startVertex);
                DFS(graph, startVertex);
                break;
            case 3:
                printf("Enter start vertex for DFS (Non-Recursive): ");
                scanf("%d", &startVertex);
                DFSNonRecursive(graph, startVertex);
                break;
            case 4:
                printGraph(graph);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);
    freeGraph(graph);
    return 0;
} 