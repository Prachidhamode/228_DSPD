#include <stdio.h>
#include <stdlib.h>

#define NODES 9
#define MAX 20

int graph[NODES + 1][NODES + 1];  // adjacency matrix
int visited[NODES + 1];

// ---------- Queue for BFS ----------
int queue[MAX], front = -1, rear = -1;
void enqueue(int v) {
    if (rear == MAX - 1)
        return;
    if (front == -1)
        front = 0;
    queue[++rear] = v;
}
int dequeue() {
    if (front == -1 || front > rear)
        return -1;
    return queue[front++];
}

// ---------- Stack for DFS ----------
int stack[MAX];
int top = -1;
void push(int v) {
    stack[++top] = v;
}
int pop() {
    if (top == -1)
        return -1;
    return stack[top--];
}

// ---------- BFS Function ----------
void BFS(int start) {
    int i, v;
    for (i = 1; i <= NODES; i++)
        visited[i] = 0;

    front = rear = -1;
    enqueue(start);
    visited[start] = 1;

    printf("\nBFS Order: ");
    while ((v = dequeue()) != -1) {
        printf("%d ", v);
        // Add neighbors in increasing order
        for (i = 1; i <= NODES; i++) {
            if (graph[v][i] && !visited[i]) {
                enqueue(i);
                visited[i] = 1;
            }
        }
    }
    printf("\n");
}

// ---------- DFS Function ----------
void DFS(int start) {
    int i, v;
    for (i = 1; i <= NODES; i++)
        visited[i] = 0;

    top = -1;
    push(start);

    printf("\nDFS Order: ");
    while ((v = pop()) != -1) {
        if (!visited[v]) {
            visited[v] = 1;
            printf("%d ", v);
            // Push neighbors in decreasing order
            for (i = NODES; i >= 1; i--) {
                if (graph[v][i] && !visited[i])
                    push(i);
            }
        }
    }
    printf("\n");
}

// ---------- Build 3x3 Grid Graph ----------
void buildGraph() {
    int i;
    // Each node connected to its up/down/left/right neighbor
    for (i = 1; i <= NODES; i++) {
        if (i % 3 != 0)          // right neighbor
            graph[i][i + 1] = graph[i + 1][i] = 1;
        if (i + 3 <= NODES)      // bottom neighbor
            graph[i][i + 3] = graph[i + 3][i] = 1;
    }
}

// ---------- Main Function ----------
int main() {
    buildGraph();

    printf("3x3 Grid Graph (Nodes 1–9)\n");
    printf("Edges between adjacent nodes established.\n");

    BFS(1);
    DFS(1);

    return 0;
}