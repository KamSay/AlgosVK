#include <queue>
#include <iostream>
#include <cassert>
#include "ListGraph.h"



ListGraph::ListGraph(int vertexCount)
{
    assert(vertexCount > 0);
    adjList.resize(vertexCount);
    prevAdjList.resize(vertexCount);
}

ListGraph::ListGraph(const IGraph& g)
{
    adjList.resize(g.VerticesCount());
    prevAdjList.resize(g.VerticesCount());
    for (int i = 0; i < g.VerticesCount(); ++i) {
        adjList[i] = g.GetNextVertices(i);
        prevAdjList[i] = g.GetPrevVertices(i);
    }
}

void ListGraph::AddEdge(int from, int to)
{
    assert(from >= 0 && from < adjList.size());
    assert(to>= 0 && to < adjList.size());
    adjList[from].push_back(to);
    prevAdjList[to].push_back(from);
}

int ListGraph::VerticesCount() const
{
    return static_cast<int>(adjList.size());
}

std::vector<int> ListGraph::GetNextVertices(int vertex) const
{
    assert(vertex >= 0 && vertex < adjList.size());
    return adjList[vertex];
}

std::vector<int> ListGraph::GetPrevVertices(int vertex) const
{
    assert(vertex >= 0 && vertex < adjList.size());
    return prevAdjList[vertex];
}
