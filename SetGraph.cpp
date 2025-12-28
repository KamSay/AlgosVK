#include "SetGraph.h"
#include <cassert>

SetGraph::SetGraph(int verticesCount) {
    nextV.resize(verticesCount);
    prevV.resize(verticesCount);
}

SetGraph::SetGraph(const IGraph& other): SetGraph(other.VerticesCount()) {
    for (int v = 0; v < other.VerticesCount(); ++v) {
        for (int to : other.GetNextVertices(v)) {
            AddEdge(v, to);
        }
    }
}

void SetGraph::AddEdge(int from, int to) {
    assert(0 <= from && from < VerticesCount());
    assert(0 <= to && to < VerticesCount());
    nextV[from].insert(to);
    prevV[to].insert(from);
}

int SetGraph::VerticesCount() const {
    return static_cast<int>(nextV.size());
}

std::vector<int> SetGraph::GetNextVertices(int vertex) const {
    assert(0 <= vertex && vertex < VerticesCount());

    std::vector<int> res;
    for (int to : nextV[vertex]) res.push_back(to);
    return res;
}

std::vector<int> SetGraph::GetPrevVertices(int vertex) const {
    assert(0 <= vertex && vertex < VerticesCount());

    std::vector<int> res;
    for (int from : prevV[vertex]) res.push_back(from);
    return res;
}
