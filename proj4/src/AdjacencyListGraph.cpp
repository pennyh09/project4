#include "AdjacencyListGraph.h"
#include <queue>
#include <stack>
#include <vector>
#include <limits>
#include <cmath>
#include <functional>
#include <utility>

std::size_t CAdjacencyListGraph::VertexCount() const noexcept {
    return activeCount;
}


bool CAdjacencyListGraph::GetVertexTag(
    TVertexID id,
    TVertexTag &tag) const noexcept {
        if(id >= vertices.size()){
            return false;
        }

        if(vertices[id].active==false){
            return false;
        }
    tag = vertices[id].tag;
    return true;

}
//get the id and tag, check whether the id is in range, vertices is active and copy the tag
//return true or false

bool CAdjacencyListGraph::GetVertexNeighbors(
    TVertexID id,
    std::vector<TVertexID> &neighbors) const noexcept {
    if (id >= vertices.size()) {
        return false;
    }

    if (!vertices[id].active) {
        return false;
    }

    neighbors.clear();

    for(std::size_t i = 0 ; i < vertices[id].edges.size() ; i++){
        neighbors.push_back(vertices[id].edges[i].first);
    }

return true;

}
//return a vector of the id of the neigbors of a vertex

CGraph::TVertexID CAdjacencyListGraph::AddVertex(
    TVertexTag tag) noexcept {
        TVertexID id = vertices.size();
        vertices.push_back({tag, true, {}});
        activeCount ++;
        return id;


}
//add a vertex into the vector and update it variables

bool CAdjacencyListGraph::RemoveVertex(
    TVertexID id) noexcept {
        if(id >= vertices.size()){
            return false;
        }
        if(!vertices[id].active){
         return false;
        }

        for(std::size_t i = 0 ; i < vertices.size() ; i++){
            for (std::size_t j = 0; j < vertices[i].edges.size();) {
            if(vertices[i].edges[j].first == id){
                vertices[i].edges.erase(vertices[i].edges.begin() + j);
            }else{
                j++;
            }
        }

    
    }

        //remove all that points to id 
        vertices[id].edges.clear();
        //clear id edges

    vertices[id].active = false;
    activeCount--;

        return true;




}

bool CAdjacencyListGraph::SetVertexTag(
    TVertexID id,
    TVertexTag tag) noexcept {
        if(id >= vertices.size()){
            return false;
        }
        if(!vertices[id].active ){
            return false;
        }
        vertices[id].tag = tag;
        return true;

}




bool CAdjacencyListGraph::EdgeExists(
    TVertexID src,
    TVertexID dest) const noexcept {
    if (src >= vertices.size() || dest >= vertices.size()) {
        return false;
    }

    if (!vertices[src].active || !vertices[dest].active) {
        return false;
    }
    //corner case to check id and activeness 

    for(std::size_t i = 0 ; i < vertices[src].edges.size(); i ++){
        if(vertices[src].edges[i].first == dest){
            return true;
        }
    }
    //check whether if a edge from src to dest exists in the edges vector
    return false;

}
// check whether the a source has a destination to a path 

bool CAdjacencyListGraph::GetEdgeWeight(
    TVertexID src,
    TVertexID dest,
    double &weight) const noexcept {
    if (src >= vertices.size() || dest >= vertices.size()) {
        return false;
    }

    if (!vertices[src].active || !vertices[dest].active) {
        return false;
    }

    for(std::size_t i = 0 ; i < vertices[src].edges.size(); i ++){
        if(vertices[src].edges[i].first == dest){
            weight = vertices[src].edges[i].second;
            return true;
        }
    }
    return false;


}


bool CAdjacencyListGraph::AddEdge(
    TVertexID src,
    TVertexID dest,
    double weight,
    bool bidir) noexcept {

    if (src >= vertices.size() || dest >= vertices.size()) {
        return false;
    }

    if (!vertices[src].active || !vertices[dest].active) {
        return false;
    }

    if (EdgeExists(src, dest)) {
        return false;
    }

    if (bidir && EdgeExists(dest, src)) {
        return false;
    }

    vertices[src].edges.push_back({dest, weight});

    if (bidir && src != dest) {
        vertices[dest].edges.push_back({src, weight});
    }

    return true;
}


bool CAdjacencyListGraph::RemoveEdge(
    TVertexID src,
    TVertexID dest) noexcept {
    if (src >= vertices.size() || dest >= vertices.size()) {
        return false;
    }

    if (!vertices[src].active || !vertices[dest].active) {
        return false;
    }

    for (std::size_t i = 0; i < vertices[src].edges.size(); i++) {
        if (vertices[src].edges[i].first == dest) {
            vertices[src].edges.erase(vertices[src].edges.begin() + i);
            return true;
        }
    }

    return false;

}

bool CAdjacencyListGraph::SetEdgeWeight(
    TVertexID src,
    TVertexID dest,
    double weight) noexcept {
    if (src >= vertices.size() || dest >= vertices.size()) {
        return false;
    }

    if (!vertices[src].active || !vertices[dest].active) {
        return false;
    }

    for(std::size_t i = 0 ; i < vertices[src].edges.size() ; i++ ){
        if(vertices[src].edges[i].first == dest){
           vertices[src].edges[i].second = weight;
           return true;
        }
    }

    return false;


}
//change the path weight for   a path that goes from src to dest 





void CAdjacencyListGraph::BreadthFirstSearchUnweighted(
    TVertexID start,
    const TTraversalFunction &callback) const noexcept {

    if (start >= vertices.size() || !vertices[start].active) {
        return;
    }

    std::queue<TVertexID> q;
    std::vector<bool> visited(vertices.size(), false);
    std::vector<TVertexID> parent(vertices.size(), VertexIDInvalid);
    std::vector<std::size_t> depth(vertices.size(), 0);

    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        TVertexID current = q.front();
        q.pop();

        auto result = callback(
            current,
            parent[current],
            depth[current],
            EdgeWeightInvalid
        );

        if (result == EGraphTraversal::Stop) {
            return;
        }

        if (result == EGraphTraversal::SkipNeighbors) {
            continue;
        }

        for (const auto &edge : vertices[current].edges) {
            TVertexID neighbor = edge.first;

            if (!visited[neighbor] && vertices[neighbor].active) {
                visited[neighbor] = true;
                parent[neighbor] = current;
                depth[neighbor] = depth[current] + 1;

                q.push(neighbor);
            }
        }
    }
}



void CAdjacencyListGraph::DepthFirstSearch(
    TVertexID start,
    const TTraversalFunction &callback) const noexcept {

    if (start >= vertices.size() || !vertices[start].active) {
        return;
    }

    struct STraversal {
        TVertexID vertex;
        TVertexID parent;
        std::size_t depth;
    };

    std::stack<STraversal> s;
    std::vector<bool> visited(vertices.size(), false);

    s.push({start, VertexIDInvalid, 0});

    while (!s.empty()) {
        STraversal current = s.top();
        s.pop();

        if (visited[current.vertex]) {
            continue;
        }

        visited[current.vertex] = true;

        auto result = callback(
            current.vertex,
            current.parent,
            current.depth,
            static_cast<double>(current.depth)
        );

        if (result == EGraphTraversal::Stop) {
            return;
        }

        if (result == EGraphTraversal::SkipNeighbors) {
            continue;
        }

        const auto &edges = vertices[current.vertex].edges;

        for (auto it = edges.rbegin(); it != edges.rend(); ++it) {
            TVertexID neighbor = it->first;

            if (!visited[neighbor] && vertices[neighbor].active) {
                s.push({
                    neighbor,
                    current.vertex,
                    current.depth + 1
                });
            }
        }
    }
}



bool CAdjacencyListGraph::BreadthFirstSearchWeighted(
    TVertexID start,
    const TTraversalFunction &callback) const noexcept {

    if (start >= vertices.size() || !vertices[start].active) {
        return false;
    }

    using TEntry = std::pair<double, TVertexID>;

    std::vector<TEntry> q;

    std::vector<bool> visited(vertices.size(), false);

    std::vector<double> distance(
        vertices.size(),
        std::numeric_limits<double>::infinity()
    );

    std::vector<TVertexID> parent(
        vertices.size(), VertexIDInvalid
    );

    std::vector<std::size_t> depth(vertices.size(), 0);

    distance[start] = 0;
    q.push_back({0, start});

    while (!q.empty()) {
        std::size_t minIndex = 0;

    for (std::size_t i = 1; i < q.size(); i++) {
        if (q[i].first < q[minIndex].first) {
            minIndex = i;
        }
    }

    TVertexID current = q[minIndex].second;
    q.erase(q.begin() + minIndex);

        if (visited[current]) {
            continue;
        }

        visited[current] = true;

        auto result = callback(
            current,
            parent[current],
            depth[current],
            distance[current]
        );

        if (result == EGraphTraversal::Stop) {
            return true;
        }

        if (result == EGraphTraversal::SkipNeighbors) {
            continue;
        }

        for (const auto &edge : vertices[current].edges) {
            TVertexID neighbor = edge.first;
            double weight = edge.second;

            if (!vertices[neighbor].active) {
                continue;
            }

            if (!std::isfinite(weight) || weight < 0) {
                return false;
            }

            if (visited[neighbor]) {
                continue;
            }

            double newDistance = distance[current] + weight;

            if (newDistance < distance[neighbor]) {
                distance[neighbor] = newDistance;
                parent[neighbor] = current;
                depth[neighbor] = depth[current] + 1;

                q.push_back({newDistance, neighbor});
            }
        }
    }

    return true;
}

bool CAdjacencyListGraph::BacktrackColor(
    std::size_t index,
    const std::vector<TVertexID>& activeVertices,
    std::vector<bool>& assigned,
    std::size_t maxcolors) noexcept {

    if (index == activeVertices.size()) {
        return true;
    }

    TVertexID id = activeVertices[index];

    if (EdgeExists(id, id)) {
        return false;
    }

    for (TVertexTag color = 0; color < maxcolors; color++) {

        bool valid = true;

        // Check neighboring vertices
    for (TVertexID other = 0; other < vertices.size(); other++) {
        if (!vertices[other].active || !assigned[other]) {
            continue;
        }

        if ((EdgeExists(id, other) || EdgeExists(other, id)) &&
            vertices[other].tag == color) {
            valid = false;
            break;
            }
    }

        if (!valid) {
            continue;
        }

        vertices[id].tag = color;
        assigned[id] = true;

        if (BacktrackColor(index + 1, activeVertices,
                           assigned, maxcolors)) {
            return true;
        }

        assigned[id] = false;
    }

    return false;
}

bool CAdjacencyListGraph::ColorVertices(
    std::size_t maxcolors,
    bool keepcurrent,
    bool keepbest) noexcept {

    if (maxcolors == 0) {
        return activeCount == 0;
    }

    std::vector<TVertexID> activeVertices;
    //id of vertices that still exists in the list 

    std::vector<TVertexTag> originalTags;
    //save the existing ids current tag, so we can restore when coloring fails

    for(TVertexID  i = 0 ; i<vertices.size() ; i++){
        if(vertices[i].active){
            activeVertices.push_back(i);
            originalTags.push_back(vertices[i].tag);
        }
    }
    //add vertices to the vectors

    std::vector<bool> assigned(vertices.size(), false);

    bool success = BacktrackColor( 0, activeVertices, assigned, maxcolors);

    if (!success) {
        for (std::size_t i = 0; i < activeVertices.size(); i++) {
            vertices[activeVertices[i]].tag = originalTags[i];
        }
    }

return success;
}


    





bool CAdjacencyListGraph::ForEach(
    const TTraversalFunction &callback) const noexcept {

    for (std::size_t i = 0; i < vertices.size(); i++) {

        if (!vertices[i].active) {
            continue;
        }

        auto result = callback(
            i,
            VertexIDInvalid,
            0,
            0.0
        );

        if (result == EGraphTraversal::Stop) {
            return false;
        }
    }

    return true;
}

