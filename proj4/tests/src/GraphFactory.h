
#include "Graph.h"
#include "AdjacencyListGraph.h"
#include <memory>
#include <tuple>

template <typename T>
struct SGraphFactory;

using TGraphEdge = std::tuple<
    CGraph::TVertexID,
    CGraph::TVertexID,
    double,
    bool
>;

template<>
struct SGraphFactory<CAdjacencyListGraph> {
    static std::unique_ptr<CGraph> Create(
        const std::vector<CGraph::TVertexTag>& tags,
        const std::vector<TGraphEdge>& edges = {}) {

        auto graph = std::make_unique<CAdjacencyListGraph>();

        for (const auto &tag : tags) {
            graph->AddVertex(tag);
        }

        for (const auto &[src, dest, weight, bidir] : edges) {
            graph->AddEdge(src, dest, weight, bidir);
        }

        return graph;
    }
};
