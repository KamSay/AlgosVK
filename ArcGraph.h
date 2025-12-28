#pragma once

#include "IGraph.h"
#include <vector>

class ArcGraph: public IGraph {
public:
    ArcGraph(int verticesCount);
    ArcGraph(const IGraph& other);

    void AddEdge(int from, int to) override;
    int VerticesCount() const override;
    std::vector<int> GetNextVertices(int vertex) const override;
    std::vector<int> GetPrevVertices(int vertex) const override;

private:
    int n = 0;
    std::vector<std::pair<int, int>> edges;
};
