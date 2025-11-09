#include <stdio.h>
#include <limits.h>

#define MAX 20
#define INF 9999

void dijkstra(int graph[MAX][MAX], int n, int start) {
    int distance[MAX], visited[MAX], parent[MAX];
    int i, j, min, nextNode;

    // Initialize all distances and visited flags
    for (i = 1; i <= n; i++) {
        distance[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }

    distance[start] = 0;

    for (i = 1; i <= n - 1; i++) {
        // Find node with minimum distance
        min = INF;
        for (j = 1; j <= n; j++) {
            if (!visited[j] && distance[j] < min) {
                min = distance[j];
                nextNode = j;
            }
        }

        visited[nextNode] = 1;

        // Update distances of neighbors
        for (j = 1; j <= n; j++) {
            if (graph[nextNode][j] && !visited[j]) {
                if (distance[nextNode] + graph[nextNode][j] < distance[j]) {
                    distance[j] = distance[nextNode] + graph[nextNode][j];
                    parent[j] = nextNode;
                }
            }
        }
    }

    // Display shortest distances
    printf("\nShortest distances from node %d:\n", start);
    for (i = 1; i <= n; i++) {
        if (distance[i] == INF)
            printf("Node %d : -1 (Unreachable)\n", i);
        else
            printf("Node %d : %d\n", i, distance[i]);
    }

    // Display shortest-path tree
    printf("\nShortest Path Tree (Subtree):\n");
    for (i = 1; i <= n; i++) {
        if (i != start && parent[i] != -1)
            printf("%d -> %d (Weight = %d)\n", parent[i], i, graph[parent[i]][i]);
    }
}

int main() {
    int graph[MAX][MAX];
    int n, e, i, u, v, w, start;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    // Initialize graph
    for (i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            graph[i][j] = 0;

    printf("Enter number of edges: ");
    scanf("%d", &e);

    printf("Enter edges (u v w):\n");
    for (i = 0; i < e; i++) {
        scanf("%d %d %d", &u, &v, &w);
        graph[u][v] = w;
        graph[v][u] = w;  // undirected
    }

    printf("Enter starting node: ");
    scanf("%d", &start);

    dijkstra(graph, n, start);

    return 0;
}