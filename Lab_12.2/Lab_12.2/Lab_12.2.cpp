#include <iostream>
#include <fstream>
using namespace std;

const int MAX_N = 100;
const int INF = 1000000000;

int W[MAX_N][MAX_N];
int distArr[MAX_N];
bool visited[MAX_N];
int parent_[MAX_N];
int n, m;

void initGraph()
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            W[i][j] = 0;
        }
    }
}

void initDijkstra(int start)
{
    for (int i = 0; i < n; i++)
    {
        distArr[i] = INF;
        visited[i] = false;
        parent_[i] = -1;
    }

    distArr[start] = 0;
}

int findMinVertex()
{
    int minDist = INF;
    int index = -1;

    for (int i = 0; i < n; i++)
    {
        if (!visited[i] && distArr[i] < minDist)
        {
            minDist = distArr[i];
            index = i;
        }
    }
    return index;
}

void dijkstra(int start)
{
    initDijkstra(start);

    for (int i = 0; i < n; i++)
    {
        int v = findMinVertex();
        if (v == -1) break;

        visited[v] = true;

        for (int u = 0; u < n; u++)
        {
            if (W[v][u] > 0)
            {
                if (distArr[u] > distArr[v] + W[v][u])
                {
                    distArr[u] = distArr[v] + W[v][u];
                    parent_[u] = v;
                }
            }
        }
    }
}

int main()
{
    string file;
    cout << "Enter input file name: ";
    cin >> file;

    ifstream fin(file);
    if (!fin.is_open())
    {
        cerr << "Error: cannot open file!\n";
        return 1;
    }

    fin >> n >> m;

    initGraph();

    bool hasNegative = false;

    for (int i = 0; i < m; i++)
    {
        int v, u, w;
        fin >> v >> u >> w;
        v--; u--;

        if (w < 0)
        {
            hasNegative = true;
        }

        W[v][u] = w;
    }

    fin.close();

    if (hasNegative)
    {
        cout << "Error: Dijkstra cannot process negative weights.\n";
        return 0;
    }

    int start;
    cout << "Enter start vertex: ";
    cin >> start;
    start--;

    dijkstra(start);

    cout << "\nDistance from vertex " << start + 1 << ":\n";

    for (int i = 0; i < n; i++)
    {
        cout << "Vertex " << (i + 1) << ": ";
        if (distArr[i] == INF)
            cout << "No path\n";
        else
            cout << distArr[i] << "\n";
    }

    return 0;
}
