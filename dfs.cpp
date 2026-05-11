#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

const int MAX = 100000;

vector<int> graph[MAX];
bool visited[MAX];

// Parallel DFS Function
void parallelDFS(int node) {

    // Critical section to avoid race condition
    #pragma omp critical
    {
        if (visited[node])
            return;

        visited[node] = true;
        cout << node << " ";
    }

    // Explore neighbors in parallel
    for (int i = 0; i < graph[node].size(); i++) {

        int neighbor = graph[node][i];

        if (!visited[neighbor]) {

            #pragma omp task
            parallelDFS(neighbor);
        }
    }

    #pragma omp taskwait
}

// ─────────────────────────────────────────
// MAIN
// ─────────────────────────────────────────
int main() {

    int n, m, start;

    cout << "Enter number of nodes, edges, and start node: ";
    cin >> n >> m >> start;

    cout << "Enter " << m << " edges (u v):\n";

    for (int i = 0; i < m; i++) {

        int u, v;
        cin >> u >> v;

        graph[u].push_back(v);
        graph[v].push_back(u); // Undirected graph
    }

    cout << "\nParallel DFS Traversal: ";

    // Start parallel region
    #pragma omp parallel
    {
        #pragma omp single
        {
            parallelDFS(start);
        }
    }

    cout << endl;

    return 0;
}
