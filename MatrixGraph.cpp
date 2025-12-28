#include "MatrixGraph.h"
#include <cassert>


MatrixGraph::MatrixGraph(int vertexCount) {
    n = vertexCount;
    matrix.resize(vertexCount, std::vector<int>(vertexCount, 0));
}

MatrixGraph::MatrixGraph(const IGraph& other): MatrixGraph(other.VerticesCount()) {
    for (int v = 0; v < other.VerticesCount(); ++v) {
        for (int to : other.GetNextVertices(v)) {
            AddEdge(v, to);
        }
    }
}

void MatrixGraph::AddEdge(int from, int to) {
    assert(0 <= from && from < n);
    assert(0 <= to && to < n);
    matrix[from][to] = 1;
}

int MatrixGraph::VerticesCount() const {
    return n;
}

std::vector<int> MatrixGraph::GetNextVertices(int vertex) const {
    assert(0 <= vertex && vertex < n);
    std::vector<int> res;
    for (int to = 0; to < n; ++to) {
        if (matrix[vertex][to]) res.push_back(to);
    }
    return res;
}

std::vector<int> MatrixGraph::GetPrevVertices(int vertex) const {
    assert(0 <= vertex && vertex < n);
    std::vector<int> res;
    for (int from = 0; from < n; ++from) {
        if (matrix[from][vertex]) res.push_back(from);
    }
    return res;
}
