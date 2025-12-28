#pragma once

#include "IGraph.h"
#include <unordered_set>
#include <vector>

class SetGraph : public IGraph {
public:
    SetGraph(int verticesCount);
    SetGraph(const IGraph& other);

    void AddEdge(int from, int to) override;
    int VerticesCount() const override;
    std::vector<int> GetNextVertices(int vertex) const override;
    std::vector<int> GetPrevVertices(int vertex) const override;

private:
    std::vector<std::unordered_set<int>> nextV;
    std::vector<std::unordered_set<int>> prevV;
};
