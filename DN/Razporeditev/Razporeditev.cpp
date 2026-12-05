#include <iostream>
#include <stack>
#include <vector>
#include <string>

#define MAX_NODES 100'001

using namespace std;

typedef pair<int,vector<int>> vertex;
typedef vector<vertex> graph_vector;

graph_vector graph(MAX_NODES, {0,vector<int>()}); // array sosedov, za dolocen element v grafu

void printGraph(const int max_len)
{
    for (int i = 1; i <= max_len; i++)
    {
        cout << i << ": < " << graph[i].first << ", [ ";
        for (auto n : graph[i].second)
            cout << n << ", ";
        cout << "] > "<<endl;
    }
}

/*void DFS_COLOR(graph_vector *graph,const pair<int ,vector<int>> *vertex)
{
    for (const int n_idx : vertex->second)
    {
        if ((*graph)[n_idx].first == 0) // if the vertex is uncolored, color it with the opposite color of the current vertex
        {
            (*graph)[n_idx].first  = (vertex->first == 1)? 2:1;
            DFS_COLOR(graph,&((*graph)[n_idx]));
        }
        else if ((*graph)[n_idx].first  == vertex->first)// if the vertex is the same color, the split is impossible
        {
            cout << -1 << endl;
            exit(0);
        }
        //else continue the coloring process
    }

}

void color(graph_vector graph, const int n)
{
    //vector<string> ans;
    for (int i = 1; i <= n; i++)
    {
        const auto vertex = &graph[i];
        if (vertex->first != 0) continue; // skip already colored ones

        vertex->first = 1;
        DFS_COLOR(&graph, &graph[i]);
    }

    for (int i = 1; i <= n; i++)
        cout << graph[i].first << '\n';
}*/


/**
    @brief Iteratively performs DFS to color the nodes of the graph

**/

void colorIt(const int n)
{
    // check each node
    for (int i = 1; i <= n; i++)
    {
        auto *v = &graph[i];
        if (v->first != 0) continue;
        v->first = 1; // if the color is 0 this means, that we have found the beginning of a new graph

        // iterative DFS
        stack<vertex*> s;
        s.push(v); // push the first vertex of the graph on the stack

        while (!s.empty())
        {
            auto node = s.top(); // obtain the vertex from the stack
            s.pop();

            // iterate through every child, and push it on the stack
            for (int j = node->second.size() - 1; j >= 0; j--)
            {
                vertex *child = &graph[node->second[j]];
                if (child->first == 0) // if the child has no color
                {
                    child->first = (node->first == 1)? 2:1; // paint the child with the other color
                    s.push(child); // and push it on the stack, for later traversal
                }
                else if (child->first == node->first) // else if the color is the same
                {
                    cout << -1 << endl; // no split exists
                    return;
                }

            }
        }

    }

    // print the output
    for (int i = 1; i < n; i++)
        cout << graph[i].first << '\n';
    cout << graph[n].first << endl; // flush the buffer
}


int main(int argc, char *argv[])
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    int a, b;
    for (int i = 1; i <= m; i++)
    {
        cin >> a >> b;
        graph[a].second.push_back(b);
        graph[b].second.push_back(a);
    }

    colorIt(n);
    //printGraph(n);

    return 0;
}
