// Discrete Structures Semester Project - Question 2
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int n;
vector<string> names;
vector<vector<int>> adj;

// Read a number in a given range
int readInt(string message, int low, int high)
{
    int x;

    while (true)
    {
        cout << message;
        cin >> x;

        if (!cin.fail() && x >= low && x <= high)
            return x;

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Try again.\n";
    }
}

// Find the index of a vertex
int indexOf(string name)
{
    for (int i = 0; i < (int)names.size(); i++)
    {
        if (names[i] == name)
            return i;
    }

    return -1;
}

// Print adjacency matrix
void printMatrix(vector<vector<int>> matrix)
{
    cout << "\t";

    for (int i = 0; i < n; i++)
        cout << names[i] << "\t";

    cout << "\n";

    for (int i = 0; i < n; i++)
    {
        cout << names[i] << "\t";

        for (int j = 0; j < n; j++)
            cout << matrix[i][j] << "\t";

        cout << "\n";
    }
}

// Print vertices in a set or path
void printList(vector<int> list)
{
    cout << "{";

    for (int i = 0; i < (int)list.size(); i++)
    {
        cout << names[list[i]];

        if (i < (int)list.size() - 1)
            cout << ", ";
    }

    cout << "}";
}

// Add a new vertex
int addVertex(string name)
{
    names.push_back(name);
    n++;

    for (int i = 0; i < n - 1; i++)
        adj[i].push_back(0);

    vector<int> newRow(n, 0);
    adj.push_back(newRow);

    return n - 1;
}

// Take graph input
void readGraph()
{
    n = readInt("Number of vertices: ", 1, 26);

    int maxEdges = n * (n - 1) / 2;
    int edges = readInt("Number of edges: ", 0, maxEdges);

    names.clear();

    for (int i = 0; i < n; i++)
    {
        string name;

        while (true)
        {
            cout << "Name of vertex " << i + 1 << ": ";
            cin >> name;

            if (indexOf(name) == -1)
                break;

            cout << "Name already used. Try again.\n";
        }

        names.push_back(name);
    }

    adj.assign(n, vector<int>(n, 0));

    for (int i = 0; i < edges; i++)
    {
        string a, b;

        cout << "Enter edge " << i + 1 << " (two names): ";
        cin >> a >> b;

        int u = indexOf(a);
        int v = indexOf(b);

        if (u == -1 || v == -1)
        {
            cout << "Unknown vertex. Try again.\n";
            i--;
        }
        else if (u == v)
        {
            cout << "Self-loop not allowed. Try again.\n";
            i--;
        }
        else if (adj[u][v] == 1)
        {
            cout << "Edge already exists. Try again.\n";
            i--;
        }
        else
        {
            adj[u][v] = 1;
            adj[v][u] = 1;
        }
    }
}

// BFS colouring for all components
// Also stores depth, parent and component number
int bfsColor(vector<vector<int>> matrix, vector<int>& color,
    vector<int>& depth, vector<int>& parent,
    vector<int>& comp)
{
    color.assign(n, -1);
    depth.assign(n, 0);
    parent.assign(n, -1);
    comp.assign(n, -1);

    int components = 0;

    for (int start = 0; start < n; start++)
    {
        if (color[start] != -1)
            continue;

        vector<int> q;
        int front = 0;

        q.push_back(start);
        color[start] = 0;
        comp[start] = components;

        while (front < (int)q.size())
        {
            int u = q[front];
            front++;

            for (int v = 0; v < n; v++)
            {
                if (matrix[u][v] == 1 && color[v] == -1)
                {
                    color[v] = 1 - color[u];
                    depth[v] = depth[u] + 1;
                    parent[v] = u;
                    comp[v] = components;
                    q.push_back(v);
                }
            }
        }

        components++;
    }

    return components;
}

// Find an edge having same colour at both ends
bool findConflict(vector<int> color, int& u, int& v)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (adj[i][j] == 1 && color[i] == color[j])
            {
                u = i;
                v = j;
                return true;
            }
        }
    }

    return false;
}

// Make odd cycle using BFS parents
vector<int> oddCycle(int u, int v, vector<int> parent, vector<int> depth)
{
    vector<int> left, right;

    while (u != v)
    {
        if (depth[u] >= depth[v])
        {
            left.push_back(u);
            u = parent[u];
        }
        else
        {
            right.push_back(v);
            v = parent[v];
        }
    }

    left.push_back(u);

    for (int i = (int)right.size() - 1; i >= 0; i--)
        left.push_back(right[i]);

    return left;
}

// Check whether graph is bipartite
bool isBipartite()
{
    vector<int> color, depth, parent, comp;

    bfsColor(adj, color, depth, parent, comp);

    int u, v;
    return !findConflict(color, u, v);
}

// Print the two colour sets
void printSets()
{
    vector<int> color, depth, parent, comp;
    vector<int> set1, set2;

    bfsColor(adj, color, depth, parent, comp);

    for (int i = 0; i < n; i++)
    {
        if (color[i] == 0)
            set1.push_back(i);
        else
            set2.push_back(i);
    }

    cout << "Set 1: ";
    printList(set1);

    cout << "\nSet 2: ";
    printList(set2);
    cout << "\n";
}

// Replace edge a-b with a-newVertex-b
void subdivide(int a, int b)
{
    string newName;

    if (n < 26)
        newName = string(1, char('A' + n));
    else
        newName = "V" + to_string(n);

    if (indexOf(newName) != -1)
        newName = "V" + to_string(n);

    adj[a][b] = 0;
    adj[b][a] = 0;

    int h = addVertex(newName);

    adj[a][h] = 1;
    adj[h][a] = 1;
    adj[h][b] = 1;
    adj[b][h] = 1;

    cout << "Subdivided edge " << names[a] << "-" << names[b]
        << " using new vertex " << names[h] << ".\n";
}

// Part A: Make graph bipartite
void partA()
{
    cout << "\n--- Part (a): Bipartite check ---\n";
    cout << "Adjacency matrix:\n";
    printMatrix(adj);

    int rounds = 0;

    while (true)
    {
        vector<int> color, depth, parent, comp;
        bfsColor(adj, color, depth, parent, comp);

        int u, v;

        if (!findConflict(color, u, v))
        {
            cout << "\nGraph IS bipartite.\n";
            printSets();
            break;
        }

        cout << "\nGraph is NOT bipartite. Odd cycle: ";
        vector<int> cycle = oddCycle(u, v, parent, depth);
        printList(cycle);
        cout << " (length " << cycle.size() << ")\n";

        rounds++;

        if (rounds <= 10)
        {
            int last = cycle.size() - 1;
            subdivide(cycle[last - 1], cycle[last]);
        }
        else
        {
            // Subdivide every edge whose ends have the same colour
            vector<int> edgeU, edgeV;

            for (int i = 0; i < n; i++)
            {
                for (int j = i + 1; j < n; j++)
                {
                    if (adj[i][j] == 1 && color[i] == color[j])
                    {
                        edgeU.push_back(i);
                        edgeV.push_back(j);
                    }
                }
            }

            for (int i = 0; i < (int)edgeU.size(); i++)
                subdivide(edgeU[i], edgeV[i]);
        }

        cout << "New adjacency matrix:\n";
        printMatrix(adj);
        cout << "Checking again...\n";
    }
}

// Try to build a Hamiltonian path or circuit
bool searchHamiltonian(vector<int>& path, vector<bool>& used, bool circuit)
{
    int last = path[path.size() - 1];

    if ((int)path.size() == n)
    {
        if (circuit == false)
            return true;

        if (adj[last][path[0]] == 1)
            return true;

        return false;
    }

    for (int v = 0; v < n; v++)
    {
        if (adj[last][v] == 1 && used[v] == false)
        {
            used[v] = true;
            path.push_back(v);

            if (searchHamiltonian(path, used, circuit))
                return true;

            path.pop_back();
            used[v] = false;
        }
    }

    return false;
}

// Find Hamiltonian path or circuit
bool findHamiltonian(bool circuit, vector<int>& result)
{
    if (circuit && n < 3)
        return false;

    int starts = n;

    if (circuit)
        starts = 1;

    for (int start = 0; start < starts; start++)
    {
        vector<int> path;
        vector<bool> used(n, false);

        path.push_back(start);
        used[start] = true;

        if (searchHamiltonian(path, used, circuit))
        {
            result = path;

            if (circuit)
                result.push_back(start);

            return true;
        }
    }

    return false;
}

// Explain some reasons why a Hamiltonian circuit may not exist
void diagnose()
{
    cout << "\nWhy there is no Hamiltonian circuit:\n";

    vector<int> color, depth, parent, comp;
    int originalComponents = bfsColor(adj, color, depth, parent, comp);

    vector<int> degree(n, 0);

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            degree[i] += adj[i][j];
    }

    // Check vertices having degree less than 2
    for (int i = 0; i < n; i++)
    {
        if (degree[i] < 2)
        {
            cout << names[i] << " has degree " << degree[i]
                << ". A circuit needs degree at least 2.\n";
        }
    }

    // Check bridges
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (adj[i][j] == 1)
            {
                adj[i][j] = 0;
                adj[j][i] = 0;

                int components = bfsColor(adj, color, depth, parent, comp);

                adj[i][j] = 1;
                adj[j][i] = 1;

                if (components > originalComponents)
                {
                    cout << names[i] << "-" << names[j]
                        << " is a bridge.\n";
                }
            }
        }
    }

    // Check edges forced by vertices having degree 2
    vector<vector<int>> forced(n, vector<int>(n, 0));
    vector<int> forcedDegree(n, 0);

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (adj[i][j] == 1 && (degree[i] == 2 || degree[j] == 2))
            {
                forced[i][j] = 1;
                forcedDegree[i]++;
            }
        }
    }

    int count = bfsColor(forced, color, depth, parent, comp);

    for (int c = 0; c < count; c++)
    {
        vector<int> members;
        bool allTwo = true;

        for (int i = 0; i < n; i++)
        {
            if (comp[i] == c)
            {
                members.push_back(i);

                if (forcedDegree[i] != 2)
                    allTwo = false;
            }
        }

        if (allTwo && (int)members.size() < n)
        {
            cout << "Degree-2 vertices force a smaller cycle on ";
            printList(members);
            cout << ".\n";
        }
    }
}

// Add an edge that creates a Hamiltonian circuit
bool addEdgeForCircuit(int& a, int& b)
{
    vector<int> color, depth, parent, comp;
    vector<int> result;

    bfsColor(adj, color, depth, parent, comp);

    for (int v = 0; v < n; v++)
    {
        for (int u = 0; u < v; u++)
        {
            if (adj[u][v] == 0 && color[u] != color[v])
            {
                adj[u][v] = 1;
                adj[v][u] = 1;

                if (findHamiltonian(true, result))
                {
                    a = u;
                    b = v;
                    return true;
                }

                adj[u][v] = 0;
                adj[v][u] = 0;
            }
        }
    }

    return false;
}

// Print Hamiltonian path and circuit
void printHamiltonianResults()
{
    vector<int> circuit, path;

    if (findHamiltonian(true, circuit))
    {
        cout << "Hamiltonian circuit: ";
        printList(circuit);
        cout << "\n";
    }
    else
        cout << "Hamiltonian circuit: NONE\n";

    if (findHamiltonian(false, path))
    {
        cout << "Hamiltonian path: ";
        printList(path);
        cout << "\n";
    }
    else
        cout << "Hamiltonian path: NONE\n";
}

// Part B: Make graph Hamiltonian
void partB()
{
    cout << "\n--- Part (b): Hamiltonian path and circuit ---\n";

    if (!isBipartite())
    {
        cout << "Graph is not bipartite. Run option 1 first.\n";
        return;
    }

    cout << "Adjacency matrix:\n";
    printMatrix(adj);

    cout << "\nBefore modification:\n";
    printHamiltonianResults();

    vector<int> circuit;

    if (findHamiltonian(true, circuit))
    {
        cout << "Graph already has a Hamiltonian circuit.\n";
        return;
    }

    diagnose();

    int a, b;

    if (!addEdgeForCircuit(a, b))
    {
        cout << "No single edge can create a Hamiltonian circuit.\n";
        return;
    }

    cout << "\nAdded edge " << names[a] << "-" << names[b] << ".\n";

    cout << "New adjacency matrix:\n";
    printMatrix(adj);

    cout << "\nAfter modification:\n";
    printHamiltonianResults();

    cout << "Still bipartite? ";

    if (isBipartite())
        cout << "YES\n";
    else
        cout << "NO\n";
}

// Union-Find parent array for Kruskal
vector<int> dsu;

// Find the parent of a set
int findSet(int x)
{
    if (dsu[x] != x)
        dsu[x] = findSet(dsu[x]);

    return dsu[x];
}

// Part C: Kruskal's algorithm
void partC()
{
    cout << "\n--- Part (c): Kruskal's MST ---\n";

    vector<vector<int>> weight(n, vector<int>(n, 0));
    vector<int> edgeU, edgeV, edgeW;

    // Enter weight of every edge
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (adj[i][j] == 1)
            {
                int w = readInt("Weight of edge " + names[i] + "-" + names[j] + ": ", 1, 1000000);

                weight[i][j] = w;
                weight[j][i] = w;

                edgeU.push_back(i);
                edgeV.push_back(j);
                edgeW.push_back(w);
            }
        }
    }

    cout << "\nWeighted adjacency matrix:\n";
    printMatrix(weight);

    // Check whether graph is connected
    vector<int> color, depth, parent, comp;
    int components = bfsColor(adj, color, depth, parent, comp);

    cout << "\nNumber of components: " << components << "\n";

    // Connect components if graph is disconnected
    while (components > 1)
    {
        cout << "Graph is disconnected. Adding an edge.\n";

        int largestWeight = 0;

        for (int i = 0; i < (int)edgeW.size(); i++)
        {
            if (edgeW[i] > largestWeight)
                largestWeight = edgeW[i];
        }

        int u = -1;
        int v = -1;

        // First try vertices having different colours
        for (int i = 0; i < n && u == -1; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (comp[i] == 0 && comp[j] != 0 && color[i] != color[j])
                {
                    u = i;
                    v = j;
                    break;
                }
            }
        }

        // If not found, use any two different components
        for (int i = 0; i < n && u == -1; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (comp[i] == 0 && comp[j] != 0)
                {
                    u = i;
                    v = j;
                    break;
                }
            }
        }

        int newWeight = largestWeight + 1;

        adj[u][v] = 1;
        adj[v][u] = 1;

        weight[u][v] = newWeight;
        weight[v][u] = newWeight;

        edgeU.push_back(u);
        edgeV.push_back(v);
        edgeW.push_back(newWeight);

        cout << "Added edge " << names[u] << "-" << names[v]
            << " with weight " << newWeight << ".\n";

        components = bfsColor(adj, color, depth, parent, comp);
    }

    cout << "Graph is connected.\n";
    cout << "Still bipartite? ";

    if (isBipartite())
        cout << "YES\n";
    else
        cout << "NO\n";

    // Sort edges by weight using bubble sort
    int m = edgeW.size();

    for (int i = 0; i < m - 1; i++)
    {
        for (int j = 0; j < m - 1 - i; j++)
        {
            if (edgeW[j] > edgeW[j + 1])
            {
                int temp;

                temp = edgeW[j];
                edgeW[j] = edgeW[j + 1];
                edgeW[j + 1] = temp;

                temp = edgeU[j];
                edgeU[j] = edgeU[j + 1];
                edgeU[j + 1] = temp;

                temp = edgeV[j];
                edgeV[j] = edgeV[j + 1];
                edgeV[j + 1] = temp;
            }
        }
    }

    // Start every vertex in its own set
    dsu.resize(n);

    for (int i = 0; i < n; i++)
        dsu[i] = i;

    vector<int> mstU, mstV, mstW;
    int totalWeight = 0;

    cout << "\nKruskal steps:\n";

    for (int i = 0; i < m && (int)mstU.size() < n - 1; i++)
    {
        int root1 = findSet(edgeU[i]);
        int root2 = findSet(edgeV[i]);

        cout << names[edgeU[i]] << "-" << names[edgeV[i]]
            << " (" << edgeW[i] << "): ";

        if (root1 != root2)
        {
            dsu[root1] = root2;

            mstU.push_back(edgeU[i]);
            mstV.push_back(edgeV[i]);
            mstW.push_back(edgeW[i]);

            totalWeight += edgeW[i];

            cout << "ACCEPTED\n";
        }
        else
        {
            cout << "REJECTED (cycle)\n";
        }
    }

    cout << "\nMST edges:\n";

    for (int i = 0; i < (int)mstU.size(); i++)
    {
        cout << names[mstU[i]] << "-" << names[mstV[i]]
            << " (" << mstW[i] << ")\n";
    }

    cout << "Number of MST edges: " << mstU.size() << "\n";
    cout << "Total weight = " << totalWeight << "\n";
}

// Main function
int main()
{
    readGraph();

    int choice;

    do
    {
        cout << "\n========== MENU ==========\n";
        cout << "1. Check and make graph bipartite\n";
        cout << "2. Make graph Hamiltonian\n";
        cout << "3. Kruskal's MST\n";
        cout << "0. Exit\n";

        choice = readInt("Enter choice: ", 0, 3);

        if (choice == 1)
            partA();
        else if (choice == 2)
            partB();
        else if (choice == 3)
            partC();

    } while (choice != 0);

    cout << "Goodbye.\n";

    return 0;
}
