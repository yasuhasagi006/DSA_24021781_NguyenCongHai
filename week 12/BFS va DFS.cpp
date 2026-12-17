#include <iostream>
using namespace std;

const int MAX = 100;

int n, m;
int adj[MAX][MAX];
bool visited[MAX];

void dfs(int u) {
    visited[u] = true;
    cout << u << " ";

    for (int v = 0; v < n; v++) {
        if (adj[u][v] == 1 && !visited[v]) {
            dfs(v);
        }
    }
}

void bfs(int start) {
    int queue[MAX];
    int front = 0, rear = 0;
    for (int i = 0; i < n; i++) {
        visited[i] = false;
    }

    visited[start] = true;
    queue[rear++] = start; 

    while (front < rear) {
        int u = queue[front++];
        cout << u << " ";

        for (int v = 0; v < n; v++) {
            if (adj[u][v] == 1 && !visited[v]) {
                visited[v] = true;
                queue[rear++] = v;
            }
        }
    }
}

int main() {
    cout << "Nhap so dinh (n) va so canh (m): ";
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            adj[i][j] = 0;
        }
        visited[i] = false;
    }

    cout << "Nhap " << m << " canh (u v):\n";
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    int start;
    cout << "Nhap dinh bat dau: ";
    cin >> start;

    cout << "DFS: ";
    dfs(start);
    cout << "\n";

    cout << "BFS: ";
    bfs(start);
    cout << "\n";

    return 0;
}