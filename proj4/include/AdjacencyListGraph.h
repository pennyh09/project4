
#ifndef ADJACENCY_LIST_GRAPH_H
#define ADJACENCY_LIST_GRAPH_H

#include "MutableGraph.h"
#include <vector>
#include <utility>

class CAdjacencyListGraph : public CFullMutableGraph {
private:
    struct SVertex {
        TVertexTag tag;
        bool active;
        std::vector<std::pair<TVertexID, double>> edges;
    };

    std::vector<SVertex> vertices;
    std::size_t activeCount = 0;

public:
    std::size_t VertexCount() const noexcept override;

    bool GetVertexTag(
        TVertexID id,
        TVertexTag &tag) const noexcept override;

    bool GetVertexNeighbors(
        TVertexID id,
        std::vector<TVertexID> &neighbors) const noexcept override;

    TVertexID AddVertex(
        TVertexTag tag) noexcept override;

    bool RemoveVertex(
        TVertexID id) noexcept override;

    bool SetVertexTag(
        TVertexID id,
        TVertexTag tag) noexcept override;

    bool EdgeExists(
        TVertexID src,
        TVertexID dest) const noexcept override;

    bool GetEdgeWeight(
        TVertexID src,
        TVertexID dest,
        double &weight) const noexcept override;

    bool AddEdge(
        TVertexID src,
        TVertexID dest,
        double weight = EdgeWeightInvalid,
        bool bidir = true) noexcept override;

    bool RemoveEdge(
        TVertexID src,
        TVertexID dest) noexcept override;

    bool SetEdgeWeight(
        TVertexID src,
        TVertexID dest,
        double weight) noexcept override;

    void BreadthFirstSearchUnweighted(
        TVertexID start,
        const TTraversalFunction &callback) const noexcept override;

    void DepthFirstSearch(
        TVertexID start,
        const TTraversalFunction &callback) const noexcept override;

    bool BreadthFirstSearchWeighted(
        TVertexID start,
        const TTraversalFunction &callback) const noexcept override;

    bool BacktrackColor(
        std::size_t index,
        const std::vector<TVertexID>& activeVertices,
        std::vector<bool>& assigned,
        std::size_t maxcolors)noexcept;

        
    bool ColorVertices(
        std::size_t maxcolors,
        bool keepcurrent = false,
        bool keepbest = false) noexcept override;

    bool ForEach(
        const TTraversalFunction &callback) const noexcept override;
};

#endif
