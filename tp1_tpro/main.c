
#include <stdio.h>
#define MAX 100
#ifdef WEB_VERSION
#include <emscripten.h>
#endif

/* =====================================================
   1. GRAPH UTILITIES
   ===================================================== */

void initialize_vertices(int n, int graph[MAX][MAX]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = 0;
        }
    }
}

void display_matrix(int n, int graph[MAX][MAX]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}


/* =====================================================
   2. CYCLE CONSTRUCTION
   ===================================================== */

int find_lca(int u, int v, int parent[MAX]) {
    int ancestors[MAX] = {0};

    int x = u;

    while (x != -1) {
        ancestors[x] = 1;
        x = parent[x];
    }

    x = v;

    while (x != -1 && ancestors[x] == 0) {
        x = parent[x];
    }

    return x;
}


int build_cycle(int u, int v, int lca,
                int parent[MAX], int cycle[MAX]) {

    int count = 0;
    int temp[MAX];
    int tempCount = 0;

    int x = u;

    while (x != lca) {
        cycle[count++] = x;
        x = parent[x];
    }

    cycle[count++] = lca;

    x = v;

    while (x != lca) {
        temp[tempCount++] = x;
        x = parent[x];
    }

    // Reverse the path to go from LCA to v
    for (int i = tempCount - 1; i >= 0; i--) {
        cycle[count++] = temp[i];
    }

    return count;
}


/* =====================================================
   3. SHORTEST CYCLE ALGORITHM
   ===================================================== */

// Breadth-First Search
void bfs(int graph[MAX][MAX], int n, int start,
         int visited[MAX], int distance[MAX], int parent[MAX],
         int bestCycle[MAX], int *bestLength) {

    int queue[MAX];

    int front = 0;
    int rear = 0;

    // Initialize BFS arrays
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
        distance[i] = -1;
        parent[i] = -1;
    }

    // Initialize starting vertex
    visited[start] = 1;
    distance[start] = 0;

    queue[rear++] = start;

    while (front < rear) {

        int u = queue[front++];

        for (int v = 0; v < n; v++) {

            // Discover an unvisited neighbor
            if (graph[u][v] == 1 && visited[v] == 0) {

                visited[v] = 1;
                distance[v] = distance[u] + 1;
                parent[v] = u;

                queue[rear++] = v;
            }

            // Detect a non-tree edge
            else if (v > u &&
                     graph[u][v] == 1 &&
                     visited[v] == 1 &&
                     parent[u] != v &&
                     parent[v] != u) {

                int lca = find_lca(u, v, parent);

                int length = distance[u] + distance[v]
                           - 2 * distance[lca] + 1;

                // Update the shortest cycle
                if (length < *bestLength) {

                    int currentCycle[MAX];

                    int count = build_cycle(
                        u, v, lca, parent, currentCycle
                    );

                    *bestLength = length;

                    for (int i = 0; i < count; i++) {
                        bestCycle[i] = currentCycle[i];
                    }
                }
            }
        }
    }
}


// Find the shortest cycle by running BFS from every vertex
int find_shortest_cycle(int graph[MAX][MAX],
                        int n, int bestCycle[MAX]) {

    int bestLength = n + 1;

    for (int start = 0; start < n; start++) {

        int visited[MAX];
        int distance[MAX];
        int parent[MAX];

        bfs(graph, n, start,
            visited, distance, parent,
            bestCycle, &bestLength);
    }

    if (bestLength == n + 1) {
        return 0;
    }

    return bestLength;
}

#ifdef WEB_VERSION

EMSCRIPTEN_KEEPALIVE
int solve_graph(int n, int *flatGraph, int *outCycle) {

    int graph[MAX][MAX];
    int bestCycle[MAX];

    initialize_vertices(n, graph);

    // Convert the flat array received from JavaScript
    // into the adjacency matrix used by the C algorithm.
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = flatGraph[i * n + j];
        }
    }

    int length = find_shortest_cycle(graph, n, bestCycle);

    // Copy the resulting cycle to JavaScript memory.
    for (int i = 0; i < length; i++) {
        outCycle[i] = bestCycle[i];
    }

    return length;
}

#endif


/*
   =====================================================
   ALGORITHM COMPLEXITY
   =====================================================

   TIME COMPLEXITY:

   - One BFS using an adjacency matrix: O(V^2)
   - Each detected non-tree edge:
       LCA calculation: O(V)
       Cycle construction: O(V)

   - At most O(E) candidate edges per BFS.

   - BFS is performed from every vertex.

   Overall worst-case time complexity:
   O(V^3 + V^2 * E)

   SPACE COMPLEXITY:

   - Adjacency matrix: O(V^2)
   - Auxiliary BFS arrays and cycle storage: O(V)

   Overall space complexity: O(V^2)
*/


/* =====================================================
   4. GRAPH INPUT
   ===================================================== */

void read_graph(int *n, int graph[MAX][MAX]) {

    int m;
    int u, v;

    printf("\nEnter number of vertices: ");
    scanf("%d", n);

    if (*n < 1 || *n > MAX) {
        printf("Invalid number of vertices.\n");
        *n = 0;
        return;
    }

    printf("Enter number of edges: ");
    scanf("%d", &m);

    if (m < 0 || m > (*n * (*n - 1)) / 2) {
        printf("Invalid number of edges.\n");
        *n = 0;
        return;
    }

    initialize_vertices(*n, graph);

    for (int i = 0; i < m; i++) {

        printf("Enter an edge (u v): ");
        scanf("%d %d", &u, &v);

        if (u < 0 || u >= *n || v < 0 || v >= *n || u == v) {
            printf("Invalid edge.\n");
            *n = 0;
            return;
        }

        graph[u][v] = 1;
        graph[v][u] = 1;
    }
}


/* =====================================================
   5. PREDEFINED TEST GRAPHS
   ===================================================== */

void load_test_graph(int testChoice, int *n,
                     int graph[MAX][MAX]) {

    switch (testChoice) {

        case 1:
            // Test 1: Graph without a cycle
            *n = 4;
            initialize_vertices(*n, graph);

            graph[0][1] = graph[1][0] = 1;
            graph[1][2] = graph[2][1] = 1;
            graph[2][3] = graph[3][2] = 1;
            break;


        case 2:
            // Test 2: Graph with one triangle
            *n = 3;
            initialize_vertices(*n, graph);

            graph[0][1] = graph[1][0] = 1;
            graph[1][2] = graph[2][1] = 1;
            graph[2][0] = graph[0][2] = 1;
            break;


        case 3:
            // Test 3: Graph with multiple cycles
            *n = 5;
            initialize_vertices(*n, graph);

            graph[0][1] = graph[1][0] = 1;
            graph[1][2] = graph[2][1] = 1;
            graph[2][0] = graph[0][2] = 1;

            graph[2][3] = graph[3][2] = 1;
            graph[3][4] = graph[4][3] = 1;
            graph[4][2] = graph[2][4] = 1;
            break;


        case 4:
            // Test 4: Two equal shortest cycles
            *n = 4;
            initialize_vertices(*n, graph);

            graph[0][1] = graph[1][0] = 1;
            graph[1][2] = graph[2][1] = 1;
            graph[2][3] = graph[3][2] = 1;
            graph[3][0] = graph[0][3] = 1;
            graph[0][2] = graph[2][0] = 1;
            break;


        case 5:
            // Test 5: Disconnected graph with a cycle
            *n = 6;
            initialize_vertices(*n, graph);

            graph[0][1] = graph[1][0] = 1;
            graph[1][2] = graph[2][1] = 1;
            graph[2][0] = graph[0][2] = 1;

            graph[3][4] = graph[4][3] = 1;
            break;


        default:
            printf("Invalid test choice.\n");
            *n = 0;
    }
}


/* =====================================================
   6. RESULT DISPLAY
   ===================================================== */

void display_result(int n, int graph[MAX][MAX],
                    int bestCycle[MAX]) {

    printf("\nAdjacency Matrix:\n");
    display_matrix(n, graph);

    int shortestLength = find_shortest_cycle(
        graph, n, bestCycle
    );

    if (shortestLength == 0) {

        printf("\nThe graph contains no cycle.\n");

    } else {

        printf("\nShortest cycle length: %d\n", shortestLength);

        printf("Shortest cycle: ");

        for (int i = 0; i < shortestLength; i++) {
            printf("%d -> ", bestCycle[i]);
        }

        printf("%d\n", bestCycle[0]);
    }

    // Display algorithm complexity
    printf("\nAlgorithm Complexity:\n");
    printf("Time Complexity: O(V^3 + V^2 * E)\n");
    printf("Space Complexity: O(V^2)\n");
}


/* =====================================================
   7. MAIN PROGRAM
   ===================================================== */

int main() {

    int choice;
    int testChoice;

    int n = 0;
    int graph[MAX][MAX];
    int bestCycle[MAX];

    do {

        printf("\n=================================\n");
        printf("       SHORTEST CYCLE FINDER\n");
        printf("=================================\n");

        printf("1. Enter your own graph\n");
        printf("2. Try predefined test graphs\n");
        printf("0. Exit\n");

        printf("\nChoose an option: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:

                read_graph(&n, graph);

                if (n != 0) {
                    display_result(n, graph, bestCycle);
                }

                break;


            case 2:

                // Repeat the test menu until the user returns
                do {

                    printf("\n--- PREDEFINED TESTS ---\n");

                    printf("1. Graph without a cycle\n");
                    printf("2. Graph with one triangle\n");
                    printf("3. Graph with multiple cycles\n");
                    printf("4. Graph with equal shortest cycles\n");
                    printf("5. Disconnected graph with a cycle\n");
                    printf("0. Return to main menu\n");

                    printf("\nChoose a test: ");
                    scanf("%d", &testChoice);

                    if (testChoice == 0) {
                        break;
                    }

                    load_test_graph(testChoice, &n, graph);

                    if (n != 0) {
                        display_result(n, graph, bestCycle);
                    }

                } while (testChoice != 0);

                break;


            case 0:

                printf("\nExiting program. Goodbye!\n");
                break;


            default:

                printf("\nInvalid menu choice. Try again.\n");
        }

    } while (choice != 0);

    return 0;
}
