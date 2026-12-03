
#include "MutableGridGraph.h"

#include <array>
#include <cmath>
#include <deque>
#include <functional>
#include <limits>
#include <queue>
#include <utility>

namespace {
    // Eight directions: N, NE, E, SE, S, SW, W, NW.
    constexpr std::array<int, 8> StepX{
        0, 1, 1, 1, 0, -1, -1, -1
    };

    constexpr std::array<int, 8> StepY{
        -1, -1, 0, 1, 1, 1, 0, -1
    };

    constexpr std::size_t DirectionCount = 8;
}

// Constructor: create the grid and initialize its vertices.
CGridGraphImpl::CGridGraphImpl(
    TGridCoordinate width,
    TGridCoordinate height,
    const SGridConnectionPattern &pattern)
    : DWidth(width),
      DHeight(height),
      DPattern(pattern),
      DTags(width * height, 0),
      DOverrides(width * height, GridVertexConnectionNone),
      DHasOverride(width * height, false){
}

// Check if a vertex ID exists
bool CGridGraphImpl::ValidID(TVertexID id) const noexcept{
    return id < DTags.size();
}

// Return the number of vertices
std::size_t CGridGraphImpl::VertexCount() const noexcept{
    return DTags.size();
}

// Convert (x,y) coordinates into a vertex ID
CGraph::TVertexID CGridGraphImpl::GetVertex(
    TGridCoordinate x,
    TGridCoordinate y) const noexcept{

    if(x >= DWidth || y >= DHeight){
        return VertexIDInvalid;
    }

    return y * DWidth + x;
}

// Get  vertex using a grid location
CGraph::TVertexID CGridGraphImpl::GetVertex(
    const SGridLocation &location) const noexcept{

    return GetVertex(location.DX, location.DY);
}

// Convert a vertex ID back into coordinates
bool CGridGraphImpl::GetVertexLocation(
    TVertexID id,
    SGridLocation &location) const noexcept{

    if(!ValidID(id) || DWidth == 0){
        return false;
    }

    location = {id % DWidth, id / DWidth};
    return true;
}

// Return grid width
TGridCoordinate CGridGraphImpl::Width() const noexcept{
    return DWidth;
}

// Return grid height
TGridCoordinate CGridGraphImpl::Height() const noexcept{
    return DHeight;
}

// Return the current connection pattern
SGridConnectionPattern
CGridGraphImpl::GetGridConnectionPattern() const noexcept{
    return DPattern;
}

// Choose a default connection mask based on row/column parity
TGridVertexConnectionMask CGridGraphImpl::PatternMask(
    TGridCoordinate x,
    TGridCoordinate y) const noexcept{

    if(y % 2 == 0){
        return (x % 2 == 0)
            ? DPattern.DEvenRowEvenColumn
            : DPattern.DEvenRowOddColumn;
    }

    return (x % 2 == 0)
        ? DPattern.DOddRowEvenColumn
        : DPattern.DOddRowOddColumn;
}

// Get the neighbor in one of the eight directions
CGraph::TVertexID CGridGraphImpl::NeighborID(
    TVertexID src,
    std::size_t direction) const noexcept{

    if(!ValidID(src) || DWidth == 0 ||
       direction >= DirectionCount){
        return VertexIDInvalid;
    }

    const auto x = src % DWidth;
    const auto y = src / DWidth;

    const auto dx = StepX[direction];
    const auto dy = StepY[direction];

    // Prevent moving outside the grid
    if((dx < 0 && x == 0) ||
       (dx > 0 && x == DWidth - 1) ||
       (dy < 0 && y == 0) ||
       (dy > 0 && y == DHeight - 1)){
        return VertexIDInvalid;
    }

    const auto nx = dx < 0 ? x - 1 :
                    (dx > 0 ? x + 1 : x);

    const auto ny = dy < 0 ? y - 1 :
                    (dy > 0 ? y + 1 : y);

    return GetVertex(nx, ny);
}

// Return valid connection directions for a vertex
TGridVertexConnectionMask
CGridGraphImpl::GetVertexConnectionMask(
    TVertexID id) const noexcept{

    if(!ValidID(id)){
        return GridVertexConnectionNone;
    }

    const auto x = id % DWidth;
    const auto y = id / DWidth;

    const auto requested = DHasOverride[id]
        ? DOverrides[id]
        : PatternMask(x, y);

    TGridVertexConnectionMask result =
        GridVertexConnectionNone;

    for(std::size_t dir = 0; dir < DirectionCount; ++dir){
        const auto bit =
            GridDirectionBit(static_cast<EGridDirection>(dir));

        if((requested & bit) &&
           NeighborID(id, dir) != VertexIDInvalid){
            result |= bit;
        }
    }

    return result;
}

// Update the default connection pattern.
bool CGridGraphImpl::SetGridConnectionPattern(
    const SGridConnectionPattern &pattern) noexcept{

    DPattern = pattern;
    return true;
}

// Override one vertex's connection directions.
bool CGridGraphImpl::SetVertexConnectionMask(
    TVertexID id,
    TGridVertexConnectionMask mask) noexcept{

    if(!ValidID(id)){
        return false;
    }

    DOverrides[id] = mask;
    DHasOverride[id] = true;

    return true;
}

// Remove the override and restore the default pattern
bool CGridGraphImpl::ClearVertexConnectionMask(
    TVertexID id) noexcept{

    if(!ValidID(id)){
        return false;
    }

    DHasOverride[id] = false;
    return true;
}

// Read the tag stored at a vertex
bool CGridGraphImpl::GetVertexTag(
    TVertexID id,
    TVertexTag &tag) const noexcept{

    if(!ValidID(id)){
        return false;
    }

    tag = DTags[id];
    return true;
}

// Change the tag stored at a vertex.
bool CGridGraphImpl::SetVertexTag(
    TVertexID id,
    TVertexTag tag) noexcept{

    if(!ValidID(id)){
        return false;
    }

    DTags[id] = tag;
    return true;
}

// Return a list of all connected neighbors.
bool CGridGraphImpl::GetVertexNeighbors(
    TVertexID id,
    std::vector<TVertexID> &neighbors) const noexcept{

    if(!ValidID(id)){
        return false;
    }

    neighbors.clear();

    const auto mask = GetVertexConnectionMask(id);

    for(std::size_t dir = 0; dir < DirectionCount; ++dir){
        if(mask & GridDirectionBit(
            static_cast<EGridDirection>(dir))){

            neighbors.push_back(NeighborID(id, dir));
        }
    }

    return true;
}

// Check whether a directed edge exists.
bool CGridGraphImpl::EdgeExists(
    TVertexID src,
    TVertexID dest) const noexcept{

    if(!ValidID(src) || !ValidID(dest)){
        return false;
    }

    const auto mask = GetVertexConnectionMask(src);

    for(std::size_t dir = 0; dir < DirectionCount; ++dir){
        if((mask & GridDirectionBit(
                static_cast<EGridDirection>(dir))) &&
           NeighborID(src, dir) == dest){
            return true;
        }
    }

    return false;
}

// Get an edge's weight.
// Straight = 1.0; diagonal = sqrt(2).
bool CGridGraphImpl::GetEdgeWeight(
    TVertexID src,
    TVertexID dest,
    double &weight) const noexcept{

    if(!ValidID(src) || !ValidID(dest)){
        return false;
    }

    const auto mask = GetVertexConnectionMask(src);

    for(std::size_t dir = 0; dir < DirectionCount; ++dir){
        if((mask & GridDirectionBit(
                static_cast<EGridDirection>(dir))) &&
           NeighborID(src, dir) == dest){

            weight = (dir % 2 == 0)
                ? 1.0
                : std::sqrt(2.0);

            return true;
        }
    }

    return false;
}

// BFS explores the graph level by level using a queue.
void CGridGraphImpl::BreadthFirstSearchUnweighted(
    TVertexID start,
    const TTraversalFunction &callback) const noexcept{

    if(!ValidID(start)){
        return;
    }

    std::vector<bool> visited(VertexCount(), false);

    std::vector<TVertexID> parents(
        VertexCount(), VertexIDInvalid);

    std::vector<std::size_t> depths(VertexCount(), 0);

    std::deque<TVertexID> queue;

    visited[start] = true;
    queue.push_back(start);

    while(!queue.empty()){
        const auto current = queue.front();
        queue.pop_front();

        const auto action = callback(
            current,
            parents[current],
            depths[current],
            std::numeric_limits<double>::quiet_NaN()
        );

        if(action == EGraphTraversal::Stop){
            return;
        }

        if(action == EGraphTraversal::SkipNeighbors){
            continue;
        }

        std::vector<TVertexID> neighbors;
        GetVertexNeighbors(current, neighbors);

        for(const auto neighbor : neighbors){
            if(!visited[neighbor]){
                visited[neighbor] = true;
                parents[neighbor] = current;
                depths[neighbor] = depths[current] + 1;
                queue.push_back(neighbor);
            }
        }
    }
}

// DFS explores one path deeply before backtracking.
void CGridGraphImpl::DepthFirstSearch(
    TVertexID start,
    const TTraversalFunction &callback) const noexcept{

    if(!ValidID(start)){
        return;
    }

    std::vector<bool> visited(VertexCount(), false);

    std::function<bool(TVertexID, TVertexID, std::size_t)>
        visit = [&](TVertexID current,
                    TVertexID parent,
                    std::size_t depth) -> bool {

        visited[current] = true;

        const auto action = callback(
            current,
            parent,
            depth,
            std::numeric_limits<double>::quiet_NaN()
        );

        if(action == EGraphTraversal::Stop){
            return false;
        }

        if(action == EGraphTraversal::SkipNeighbors){
            return true;
        }

        std::vector<TVertexID> neighbors;
        GetVertexNeighbors(current, neighbors);

        for(const auto next : neighbors){
            if(!visited[next] &&
               !visit(next, current, depth + 1)){
                return false;
            }
        }

        return true;
    };

    visit(start, VertexIDInvalid, 0);
}

// Weighted traversal uses Dijkstra's shortest-path algorithm.
bool CGridGraphImpl::BreadthFirstSearchWeighted(
    TVertexID start,
    const TTraversalFunction &callback) const noexcept{

    if(!ValidID(start)){
        return false;
    }

    using TQueueItem = std::pair<double, TVertexID>;

    std::priority_queue<
        TQueueItem,
        std::vector<TQueueItem>,
        std::greater<TQueueItem>
    > frontier;

    std::vector<double> distance(
        VertexCount(),
        std::numeric_limits<double>::infinity()
    );

    std::vector<TVertexID> parents(
        VertexCount(), VertexIDInvalid);

    std::vector<std::size_t> depths(
        VertexCount(), 0);

    std::vector<bool> settled(VertexCount(), false);

    distance[start] = 0.0;
    frontier.push({0.0, start});

    while(!frontier.empty()){
        const auto [cost, current] = frontier.top();
        frontier.pop();

        if(settled[current] || cost > distance[current]){
            continue;
        }

        settled[current] = true;

        const auto action = callback(
            current,
            parents[current],
            depths[current],
            cost
        );

        if(action == EGraphTraversal::Stop){
            return false;
        }

        if(action == EGraphTraversal::SkipNeighbors){
            continue;
        }

        std::vector<TVertexID> neighbors;
        GetVertexNeighbors(current, neighbors);

        for(const auto next : neighbors){
            if(settled[next]){
                continue;
            }

            double weight = 0.0;
            GetEdgeWeight(current, next, weight);

            const double candidate = cost + weight;

            if(candidate < distance[next]){
                distance[next] = candidate;
                parents[next] = current;
                depths[next] = depths[current] + 1;

                frontier.push({candidate, next});
            }
        }
    }

    return true;
}

// Visit all vertices in the grid.
bool CGridGraphImpl::ForEach(
    const TTraversalFunction &callback) const noexcept{

    for(TVertexID id = 0; id < VertexCount(); ++id){
        if(callback(
            id,
            VertexIDInvalid,
            0,
            std::numeric_limits<double>::quiet_NaN()
        ) == EGraphTraversal::Stop){
            return false;
        }
    }

    return true;
}
