#include "ArcGraph.h"
#include <cassert>

ArcGraph::ArcGraph(int vertexCount) {
    n = vertexCount;
}

ArcGraph::ArcGraph(const IGraph& other): ArcGraph(other.VerticesCount()) {
    for (int v = 0; v < other.VerticesCount(); ++v) {
        for (int to : other.GetNextVertices(v)) {
            AddEdge(v, to);
        }
    }
}

void ArcGraph::AddEdge(int from, int to) {
    assert(0 <= from && from < n);
    assert(0 <= to && to < n);
    edges.push_back({from, to});
}

int ArcGraph::VerticesCount() const {
    return n;
}

std::vector<int> ArcGraph::GetNextVertices(int vertex) const {
    assert(0 <= vertex && vertex < n);
    std::vector<int> res;
    for (const auto& e : edges) {
        if (e.first == vertex) res.push_back(e.second);
    }
    return res;
}

std::vector<int> ArcGraph::GetPrevVertices(int vertex) const {
    assert(0 <= vertex && vertex < n);
    std::vector<int> res;
    for (const auto& e : edges) {
        if (e.second == vertex) res.push_back(e.first);
    }
    return res;
}
