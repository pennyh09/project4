
#ifndef MUTABLE_GRID_GRAPH_IMPL_H
#define MUTABLE_GRID_GRAPH_IMPL_H

#include "GridGraph.h"
#include <vector>

// Grid graph implementation.
// Each vertex has an ID based on its row and column.
class CGridGraphImpl final : public CMutableGridGraph{
private:
    TGridCoordinate DWidth;
    TGridCoordinate DHeight;
    SGridConnectionPattern DPattern;

    std::vector<TVertexTag> DTags;
    std::vector<TGridVertexConnectionMask> DOverrides;
    std::vector<bool> DHasOverride;

    bool ValidID(TVertexID id) const noexcept;

    TGridVertexConnectionMask PatternMask(
        TGridCoordinate x,
        TGridCoordinate y) const noexcept;

    TVertexID NeighborID(
        TVertexID src,
        std::size_t direction) const noexcept;

public:
    CGridGraphImpl(
        TGridCoordinate width,
        TGridCoordinate height,
        const SGridConnectionPattern &pattern = {});

    ~CGridGraphImpl() override = default;

    // General graph functions
    std::size_t VertexCount() const noexcept override;

    bool GetVertexTag(
        TVertexID id,
        TVertexTag &tag) const noexcept override;

    bool GetVertexNeighbors(
        TVertexID id,
        std::vector<TVertexID> &neighbors) const noexcept override;

    bool EdgeExists(
        TVertexID src,
        TVertexID dest) const noexcept override;

    bool GetEdgeWeight(
        TVertexID src,
        TVertexID dest,
        double &weight) const noexcept override;

    void BreadthFirstSearchUnweighted(
        TVertexID start,
        const TTraversalFunction &callback) const noexcept override;

    void DepthFirstSearch(
        TVertexID start,
        const TTraversalFunction &callback) const noexcept override;

    bool BreadthFirstSearchWeighted(
        TVertexID start,
        const TTraversalFunction &callback) const noexcept override;

    bool ForEach(
        const TTraversalFunction &callback) const noexcept override;

    // Mutable vertex tags
    bool SetVertexTag(
        TVertexID id,
        TVertexTag tag) noexcept override;

    // Grid graph functions
    SGridConnectionPattern GetGridConnectionPattern()
        const noexcept override;

    TVertexID GetVertex(
        const SGridLocation &location) const noexcept override;

    TVertexID GetVertex(
        TGridCoordinate x,
        TGridCoordinate y) const noexcept override;

    TGridVertexConnectionMask GetVertexConnectionMask(
        TVertexID id) const noexcept override;

    bool GetVertexLocation(
        TVertexID id,
        SGridLocation &location) const noexcept override;

    TGridCoordinate Width() const noexcept override;
    TGridCoordinate Height() const noexcept override;

    // Mutable grid functions
    bool SetGridConnectionPattern(
        const SGridConnectionPattern &pattern) noexcept override;

    bool SetVertexConnectionMask(
        TVertexID id,
        TGridVertexConnectionMask mask) noexcept override;

    bool ClearVertexConnectionMask(
        TVertexID id) noexcept override;
};

#endif
