#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

const int MAX = 100000;

vector<int> graph[MAX];
bool visited[MAX];

void parallelDFS(int node) {

    bool alreadyVisited = false;

    // Safe checking of visited array
    #pragma omp critical
    {
        if (visited[node])
            alreadyVisited = true;
        else
            visited[node] = true;
    }

    // Return outside critical block
    if (alreadyVisited)
        return;

    cout << node << " ";

    // Create parallel tasks for neighbors
    for (int i = 0; i < graph[node].size(); i++) {

        int neighbor = graph[node][i];

        #pragma omp task
        parallelDFS(neighbor);
    }

    #pragma omp taskwait
}

int main() {

    int n, m, start;

    cout << "Enter number of nodes, edges and start node:\n";
    cin >> n >> m >> start;

    cout << "Enter edges:\n";

    for (int i = 0; i < m; i++) {

        int u, v;
        cin >> u >> v;

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    // Initialize visited array
    for (int i = 0; i < n; i++)
        visited[i] = false;

    cout << "\nParallel DFS Traversal:\n";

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
