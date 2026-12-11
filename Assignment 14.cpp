#include <iostream>
#include <queue>
using namespace std;

#define V 5

// Flight Network Graph
int graph[V][V] = {
    {0, 4, 0, 6, 0},
    {4, 0, 5, 3, 7},
    {0, 5, 0, 2, 4},
    {6, 3, 2, 0, 5},
    {0, 7, 4, 5, 0}
};

bool visited[V];

// DFS Traversal
void DFS(int v)
{
    visited[v] = true;
    cout << v << " ";

    for (int i = 0; i < V; i++)
    {
        if (graph[v][i] && !visited[i])
            DFS(i);
    }
}

// BFS Traversal
void BFS(int start)
{
    bool visit[V] = {false};
    queue<int> q;

    visit[start] = true;
    q.push(start);

    while (!q.empty())
    {
        int v = q.front();
        q.pop();

        cout << v << " ";

        for (int i = 0; i < V; i++)
        {
            if (graph[v][i] && !visit[i])
            {
                visit[i] = true;
                q.push(i);
            }
        }
    }
}

// Dijkstra Algorithm
void dijkstra(int src)
{
    int dist[V];
    bool spt[V];

    for (int i = 0; i < V; i++)
    {
        dist[i] = 9999;
        spt[i] = false;
    }

    dist[src] = 0;

    for (int count = 0; count < V - 1; count++)
    {
        int min = 9999, u;

        for (int v = 0; v < V; v++)
        {
            if (!spt[v] && dist[v] < min)
            {
                min = dist[v];
                u = v;
            }
        }

        spt[u] = true;

        for (int v = 0; v < V; v++)
        {
            if (graph[u][v] &&
                !spt[v] &&
                dist[u] + graph[u][v] < dist[v])
            {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    cout << "\n\nShortest Flight Route from Airport " << src << ":\n";

    for (int i = 0; i < V; i++)
        cout << "Airport " << i
             << " = " << dist[i] << endl;
}

// Prim's Algorithm
void primMST()
{
    int parent[V];
    int key[V];
    bool mst[V];

    for (int i = 0; i < V; i++)
    {
        key[i] = 9999;
        mst[i] = false;
    }

    key[0] = 0;
    parent[0] = -1;

    for (int count = 0; count < V - 1; count++)
    {
        int min = 9999, u;

        for (int v = 0; v < V; v++)
        {
            if (!mst[v] && key[v] < min)
            {
                min = key[v];
                u = v;
            }
        }

        mst[u] = true;

        for (int v = 0; v < V; v++)
        {
            if (graph[u][v] &&
                !mst[v] &&
                graph[u][v] < key[v])
            {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }

    cout << "\nMinimum Cost Flight Network:\n";

    for (int i = 1; i < V; i++)
    {
        cout << parent[i]
             << " - "
             << i
             << " Cost = "
             << graph[i][parent[i]]
             << endl;
    }
}

int main()
{
    cout << "DFS Traversal: ";
    DFS(0);

    cout << "\n\nBFS Traversal: ";
    BFS(0);

    dijkstra(0);

    primMST();

    return 0;
}
