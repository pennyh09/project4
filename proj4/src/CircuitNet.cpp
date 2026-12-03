
#include "CircuitNet.h"

#include <memory>
#include <vector>
#include <utility>
#include <map>
#include <set>
#include <queue>
#include <algorithm>


struct CCircuitNet::SImplementation {
    TCircuitName name;
    std::vector<SCircuitLocation> pins;
    std::vector<CCircuitTrace> traces;
};


CCircuitNet::CCircuitNet()
: DImplementation(std::make_unique<SImplementation>()) {
}

CCircuitNet::CCircuitNet(const CCircuitNet &net)
    : DImplementation(std::make_unique<SImplementation>(*net.DImplementation)) {

}

CCircuitNet::CCircuitNet(CCircuitNet &&net) noexcept
    : DImplementation(std::move(net.DImplementation)) {

}

CCircuitNet::~CCircuitNet() {

}

// Assignment Operators


CCircuitNet &CCircuitNet::operator=(const CCircuitNet &net) {
    if (this == &net) {
        return *this;
    }

    DImplementation = std::make_unique<SImplementation>(*net.DImplementation);

    return *this;
}

CCircuitNet &CCircuitNet::operator=(CCircuitNet &&net) noexcept {
    if (this == &net) {
        return *this;
    }

    DImplementation = std::move(net.DImplementation);

    return *this;
}


// Circuit Name


TCircuitName CCircuitNet::Name() const {
return DImplementation->name;

}

TCircuitName CCircuitNet::Name(const TCircuitName &name) {
    if (!name.empty()) {
        DImplementation->name = name;
    }

    return DImplementation->name;
}


// Pin Operations

std::size_t CCircuitNet::PinCount() const {
    return DImplementation->pins.size();
}

bool CCircuitNet::PinLocation(
    std::size_t index,
    SCircuitLocation &location) const {
    if(index >= DImplementation->pins.size() ){
        return false;
    }

    location = DImplementation->pins[index];
    return true;

}
//find the location of a 

bool CCircuitNet::AddPinLocation(
    const SCircuitLocation &location) {

    auto &pins = DImplementation->pins;

    if (std::find(pins.begin(), pins.end(), location)
        != pins.end()) {
        return false;
    }

    pins.push_back(location);

    return true;
}



std::size_t CCircuitNet::TraceCount() const {
    return DImplementation->traces.size();

}

bool CCircuitNet::Trace(
    std::size_t index,
    CCircuitTrace &trace) const {
    if(index >= DImplementation->traces.size() ){
        return false;
    }

    trace = DImplementation->traces[index];
    return true;


}

bool CCircuitNet::AddTrace(
    const CCircuitTrace &trace) {

    if (trace.Name() != Name()) {
        return false;
    }

    for (const auto &existing : DImplementation->traces) {

        if (existing.EdgeCount() != trace.EdgeCount()) {
            continue;
        }

        bool identical = true;

        for (std::size_t i = 0; i < trace.EdgeCount(); i++) {
            SCircuitTraceEdge edge1, edge2;

            existing.Edge(i, edge1);
            trace.Edge(i, edge2);

            if (edge1.DSource != edge2.DSource ||
                edge1.DDestination != edge2.DDestination) {

                identical = false;
                break;
            }
        }

        if (identical) {
            return false;
        }
    }

    DImplementation->traces.push_back(trace);

    return true;
}


bool CCircuitNet::IsBroken() const {

    if (DImplementation->traces.empty()) {
        return true;
    }

    for (const auto &trace : DImplementation->traces) {
        if (trace.IsBroken()) {
            return true;
        }
    }

    if (DImplementation->pins.size() <= 1) {
        return false;
    }

    std::map<SCircuitLocation,
             std::vector<SCircuitLocation>> adjacency;

    for (const auto &trace : DImplementation->traces) {
        for (std::size_t i = 0; i < trace.EdgeCount(); i++) {
            SCircuitTraceEdge edge;

            if (trace.Edge(i, edge)) {
                adjacency[edge.DSource].push_back(
                    edge.DDestination);

                adjacency[edge.DDestination].push_back(
                    edge.DSource);
            }
        }
    }

    std::set<SCircuitLocation> visited;
    std::queue<SCircuitLocation> queueOfLocations;

    visited.insert(DImplementation->pins[0]);
    queueOfLocations.push(DImplementation->pins[0]);

    while (!queueOfLocations.empty()) {
        SCircuitLocation current = queueOfLocations.front();
        queueOfLocations.pop();

        for (const auto &neighbor : adjacency[current]) {
            if (!visited.contains(neighbor)) {
                visited.insert(neighbor);
                queueOfLocations.push(neighbor);
            }
        }
    }

    for (const auto &pin : DImplementation->pins) {
        if (!visited.contains(pin)) {
            return true;
        }
    }

    return false;
}
 

bool CCircuitNet::Fix() {

    for (auto &trace : DImplementation->traces) {
        if (trace.IsBroken()) {
            if (!trace.Fix()) {
                return false;
            }
        }
    }

    return !IsBroken();
}


bool CCircuitNet::SimplifyTraces() {
      if (DImplementation->traces.empty()) {
        return false;
    }


    using TEdge = std::pair<SCircuitLocation, SCircuitLocation>;

    
    std::set<TEdge> allEdges;

    for (std::size_t i = 0; i < DImplementation->traces.size(); i++) {
        CCircuitTrace expanded = DImplementation->traces[i].Elaborate();

        for (std::size_t j = 0; j < expanded.EdgeCount(); j++) {
            SCircuitTraceEdge edge;

            if (!expanded.Edge(j, edge)) {
                return false;
            }

            SCircuitLocation a = edge.DSource;
            SCircuitLocation b = edge.DDestination;

            if (a == b) {
                continue;
            }

            if (b < a) {
                std::swap(a, b);
            }

            allEdges.insert({a, b});
        }
    }

    
    std::map<SCircuitLocation, std::set<SCircuitLocation>> adjacency;

    for (const auto &edge : allEdges) {
        adjacency[edge.first].insert(edge.second);
        adjacency[edge.second].insert(edge.first);
    }

    std::set<SCircuitLocation> pins;

    for (const auto &pin : DImplementation->pins) {
        pins.insert(pin);
    }

    std::set<SCircuitLocation> endpoints;

    for (const auto &entry : adjacency) {
        const SCircuitLocation &location = entry.first;

        if (entry.second.size() != 2 || pins.contains(location)) {
            endpoints.insert(location);
        }
    }


    std::set<TEdge> usedEdges;
    std::vector<CCircuitTrace> simplifiedTraces;

    auto makeEdge = [](SCircuitLocation a, SCircuitLocation b) {
        if (b < a) {
            std::swap(a, b);
        }
        return TEdge{a, b};
    };

    // Starting from an endpoint, follow connected segments.
    auto buildTrace = [&](SCircuitLocation start,
                          SCircuitLocation next) -> bool {

        CCircuitTrace newTrace;
        newTrace.Name(DImplementation->name);

        SCircuitLocation previous = start;
        SCircuitLocation current = next;

        while (true) {
            TEdge key = makeEdge(previous, current);

            if (usedEdges.contains(key)) {
                break;
            }

            SCircuitTraceEdge edge{previous, current};

            if (!newTrace.AddEdge(edge)) {
                return false;
            }

            usedEdges.insert(key);

           
            if (endpoints.contains(current)) {
                break;
            }

            SCircuitLocation nextLocation = previous;
            bool found = false;

            for (const auto &neighbor : adjacency[current]) {
                if (!(neighbor == previous)) {
                    nextLocation = neighbor;
                    found = true;
                    break;
                }
            }

            if (!found) {
                break;
            }

            previous = current;
            current = nextLocation;
        }

        if (newTrace.EdgeCount() > 0) {
            simplifiedTraces.push_back(newTrace.Simplify());
        }

        return true;
    };


    for (const auto &start : endpoints) {
        for (const auto &neighbor : adjacency[start]) {
            if (!usedEdges.contains(makeEdge(start, neighbor))) {
                if (!buildTrace(start, neighbor)) {
                    return false;
                }
            }
        }
    }

 
    for (const auto &edge : allEdges) {
        if (!usedEdges.contains(edge)) {
            if (!buildTrace(edge.first, edge.second)) {
                return false;
            }
        }
    }

    DImplementation->traces = std::move(simplifiedTraces);

    return true;
}
 



bool CCircuitNet::ElaborateTraces() {

    if (DImplementation->traces.empty()) {
        return false;
    }

    for (std::size_t i = 0;
         i < DImplementation->traces.size(); i++) {

        DImplementation->traces[i] =
            DImplementation->traces[i].Elaborate();
    }

    return true;
}

