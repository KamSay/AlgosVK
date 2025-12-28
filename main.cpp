#include <iostream>
#include <queue>
#include <deque>
#include <vector>
#include <functional>

#include "ListGraph.h"
#include "MatrixGraph.h"
#include "ArcGraph.h"
#include "SetGraph.h"


void BFS(const IGraph &graph, int vertex, std::vector<bool> &visited, const std::function<void(int)> &func)
{
    std::queue<int> qu;
    qu.push(vertex);
    visited[vertex] = true;

    while (!qu.empty())
    {
        int currentVertex = qu.front();
        qu.pop();

        func(currentVertex);

        for (int nextVertex: graph.GetNextVertices(currentVertex))
        {
            if (!visited[nextVertex])
            {
                visited[nextVertex] = true;
                qu.push(nextVertex);
            }
        }
    }
}

void mainBFS(const IGraph &graph, const std::function<void(int)> &func)
{
    std::vector<bool> visited(graph.VerticesCount(), false);

    for (int i = 0; i < graph.VerticesCount(); ++i)
    {
        if (!visited[i])
        {
            BFS(graph, i, visited, func);
        }
    }
}

void DFS(const IGraph &graph, int vertex, std::vector<bool> &visited, const std::function<void(int)> &func)
{
    visited[vertex] = true;
    func(vertex);

    for (int nextVertex: graph.GetNextVertices(vertex))
    {
        if (!visited[nextVertex])
        {
            DFS(graph, nextVertex, visited, func);
        }
    }
}

void mainDFS(const IGraph &graph, const std::function<void(int)> &func)
{
    std::vector<bool> visited(graph.VerticesCount(), false);

    for (int i = 0; i < graph.VerticesCount(); ++i)
    {
        if (!visited[i])
        {
            DFS(graph, i, visited, func);
        }
    }
}

void topologicalSortInternal(const IGraph &graph, int vertex, std::vector<bool> &visited, std::deque<int> &sorted)
{
    visited[vertex] = true;

    for (int nextVertex: graph.GetNextVertices(vertex))
    {
        if (!visited[nextVertex])
        {
            topologicalSortInternal(graph, nextVertex, visited, sorted);
        }
    }

    sorted.push_front(vertex);
}

std::deque<int> topologicalSort(const IGraph &graph)
{
    std::deque<int> sorted;
    std::vector<bool> visited(graph.VerticesCount(), false);

    for (int i = 0; i < graph.VerticesCount(); ++i)
    {
        if (!visited[i])
        {
            topologicalSortInternal(graph, i, visited, sorted);
        }
    }

    return sorted;
}


void printHeader(const char* name) {
    std::cout << "==== " << name << " ====" << std::endl;
}

void printVerticesCount(const IGraph& g, const char* name) {
    std::cout << name << ".VerticesCount() = " << g.VerticesCount() << std::endl;
}

void printBFSandDFS(const IGraph& g)
{
    std::cout << "BFS: ";
    mainBFS(g, [](int v){ std::cout << v << " "; });
    std::cout << std::endl;

    std::cout << "DFS: ";
    mainDFS(g, [](int v){ std::cout << v << " "; });
    std::cout << std::endl;
}

static void printTopologicalSort(const IGraph& g)
{
    std::cout << "Topological sort: ";
    for (int v : topologicalSort(g)) std::cout << v << " ";
    std::cout << std::endl;
}





int main(int argc, const char * argv[]) {
    ListGraph listGraph(7);
    listGraph.AddEdge(0, 1);
    listGraph.AddEdge(0, 5);
    listGraph.AddEdge(1, 2);
    listGraph.AddEdge(1, 3);
    listGraph.AddEdge(1, 5);
    listGraph.AddEdge(1, 6);
    listGraph.AddEdge(3, 2);
    listGraph.AddEdge(3, 4);
    listGraph.AddEdge(3, 6);
    listGraph.AddEdge(5, 4);
    listGraph.AddEdge(5, 6);
    listGraph.AddEdge(6, 4);

    printHeader("ORIGINAL ListGraph");
    printVerticesCount(listGraph, "listGraph");
    printBFSandDFS(listGraph);
    printTopologicalSort(listGraph);
    std::cout << std::endl;

    MatrixGraph matrixGraph(listGraph);
    ArcGraph arcGraph(matrixGraph);
    SetGraph setGraph(arcGraph);

    printHeader("MatrixGraph(from ListGraph)");
    printVerticesCount(matrixGraph, "matrixGraph");
    printBFSandDFS(matrixGraph);
    printTopologicalSort(matrixGraph);
    std::cout << std::endl;

    printHeader("ArcGraph(from MatrixGraph)");
    printVerticesCount(arcGraph, "arcGraph");
    printBFSandDFS(arcGraph);
    printTopologicalSort(arcGraph);
    std::cout << std::endl;

    printHeader("SetGraph(from ArcGraph)");
    printVerticesCount(setGraph, "setGraph");
    printBFSandDFS(setGraph);
    printTopologicalSort(setGraph);
    std::cout << std::endl;

    return 0;
}
