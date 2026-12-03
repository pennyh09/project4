
#include "CircuitTrace.h"

#include <memory>
#include <vector>
#include <utility>
#include <algorithm>


struct CCircuitTrace::SImplementation {
    TCircuitName name;
    std::vector<SCircuitLocation> locations;
    std::vector<SCircuitTraceEdge> edges;
};



CCircuitTrace::CCircuitTrace()
    : DImplementation(std::make_unique<SImplementation>()) {
}

CCircuitTrace::CCircuitTrace(const CCircuitTrace &trace)
    : DImplementation(
          trace.DImplementation
              ? std::make_unique<SImplementation>(*trace.DImplementation)
              : nullptr) {
}

CCircuitTrace::CCircuitTrace(CCircuitTrace &&trace) noexcept
    : DImplementation(std::move(trace.DImplementation)) {
}

CCircuitTrace::~CCircuitTrace() {
}



CCircuitTrace &CCircuitTrace::operator=(const CCircuitTrace &trace) {
    if (this == &trace) {
        return *this;
    }

    if (trace.DImplementation) {
        DImplementation =
            std::make_unique<SImplementation>(*trace.DImplementation);
    } else {
        DImplementation.reset();
    }

    return *this;
}

CCircuitTrace &CCircuitTrace::operator=(CCircuitTrace &&trace) noexcept {
    if (this == &trace) {
        return *this;
    }

    DImplementation = std::move(trace.DImplementation);

    return *this;
}

TCircuitName CCircuitTrace::Name() const {
    return DImplementation
        ? DImplementation->name
        : TCircuitName{};
}


TCircuitName CCircuitTrace::Name(const TCircuitName &name) {
    if (!DImplementation) {
        DImplementation = std::make_unique<SImplementation>();
    }

    if (!name.empty()) {
        DImplementation->name = name;
    }

    return DImplementation->name;
}


std::size_t CCircuitTrace::LocationCount() const {
    return DImplementation->locations.size();
}

bool CCircuitTrace::Location(
    std::size_t index,
    SCircuitLocation &location) const {

    if (index >= DImplementation->locations.size()) {
        return false;
    }

    location = DImplementation->locations[index];
    return true;
}



std::size_t CCircuitTrace::EdgeCount() const {
    return DImplementation->edges.size();
}

bool CCircuitTrace::Edge(
    std::size_t index,
    SCircuitTraceEdge &edge) const {

    if (index >= DImplementation->edges.size()) {
        return false;
    }

    edge = DImplementation->edges[index];
    return true;
}


bool CCircuitTrace::SourceDestinationAsEdge(
    SCircuitTraceEdge &edge) const {

    if (!DImplementation ||
        DImplementation->edges.empty()) {
        return false;
    }

    edge.DSource =
        DImplementation->edges.front().DSource;

    edge.DDestination =
        DImplementation->edges.back().DDestination;

    return true;
}





bool CCircuitTrace::AddEdge(const SCircuitTraceEdge &edge) {
    if (!DImplementation) {
        DImplementation = std::make_unique<SImplementation>();
    }

    if (edge.DSource == edge.DDestination) {
        return false;
    }

    for (const auto &existing : DImplementation->edges) {
        if ((existing.DSource == edge.DSource &&
             existing.DDestination == edge.DDestination) ||
            (existing.DSource == edge.DDestination &&
             existing.DDestination == edge.DSource)) {
            return false;
        }
    }

    DImplementation->edges.push_back(edge);

    auto &locations = DImplementation->locations;

    if (std::find(locations.begin(), locations.end(),
                  edge.DSource) == locations.end()) {
        locations.push_back(edge.DSource);
    }

    if (std::find(locations.begin(), locations.end(),
                  edge.DDestination) == locations.end()) {
        locations.push_back(edge.DDestination);
    }

    return true;
}
 

bool CCircuitTrace::ConcatenateTrace(const CCircuitTrace &trace) {
    if (this == &trace || trace.EdgeCount() == 0) {
        return false;
    }

    if (EdgeCount() == 0) {
        CCircuitTrace combined;
        combined.Name(Name());

        for (const auto &edge : trace.DImplementation->edges) {
            if (!combined.AddEdge(edge)) {
                return false;
            }
        }

        *this = std::move(combined);
        return true;
    }

    auto ownEdges = DImplementation->edges;
    auto otherEdges = trace.DImplementation->edges;

    SCircuitLocation ownStart = ownEdges.front().DSource;
    SCircuitLocation ownEnd = ownEdges.back().DDestination;

    SCircuitLocation otherStart = otherEdges.front().DSource;
    SCircuitLocation otherEnd = otherEdges.back().DDestination;

    bool prepend = false;
    bool reverse = false;

    if (ownEnd == otherStart) {
        prepend = false;
        reverse = false;
    }
    else if (ownEnd == otherEnd) {
        prepend = false;
        reverse = true;
    }
    else if (ownStart == otherEnd) {
        prepend = true;
        reverse = false;
    }
    else if (ownStart == otherStart) {
        prepend = true;
        reverse = true;
    }
    else {
        return false;
    }

    if (reverse) {
        std::reverse(otherEdges.begin(), otherEdges.end());

        for (auto &edge : otherEdges) {
            std::swap(edge.DSource, edge.DDestination);
        }
    }

    CCircuitTrace combined;
    combined.Name(Name());

    if (prepend) {
        for (const auto &edge : otherEdges) {
            if (!combined.AddEdge(edge)) {
                return false;
            }
        }

        for (const auto &edge : ownEdges) {
            if (!combined.AddEdge(edge)) {
                return false;
            }
        }
    }
    else {
        for (const auto &edge : ownEdges) {
            if (!combined.AddEdge(edge)) {
                return false;
            }
        }

        for (const auto &edge : otherEdges) {
            if (!combined.AddEdge(edge)) {
                return false;
            }
        }
    }

    *this = std::move(combined);

    return true;
}




bool CCircuitTrace::IsBroken() const {
    if (!DImplementation ||
        DImplementation->edges.size() <= 1) {
        return false;
    }

    for (std::size_t i = 1;
         i < DImplementation->edges.size(); i++) {

        if (DImplementation->edges[i - 1].DDestination !=
            DImplementation->edges[i].DSource) {

            return true;
        }
    }

    return false;
}



bool CCircuitTrace::Fix() {
    if (!IsBroken()) {
        return true;
    }

    CCircuitTrace fixedTrace;
    fixedTrace.Name(Name());

    for (std::size_t i = 0;
         i < DImplementation->edges.size(); i++) {

        if (i > 0) {
            SCircuitLocation previous =
                DImplementation->edges[i - 1].DDestination;

            SCircuitLocation current =
                DImplementation->edges[i].DSource;

            if (previous != current) {

                std::size_t dx =
                    current.DX >= previous.DX
                    ? current.DX - previous.DX
                    : previous.DX - current.DX;

                std::size_t dy =
                    current.DY >= previous.DY
                    ? current.DY - previous.DY
                    : previous.DY - current.DY;

                std::size_t diagonal = std::min(dx, dy);

                SCircuitLocation middle = previous;

                if (current.DX > previous.DX) {
                    middle.DX += diagonal;
                }
                else if (current.DX < previous.DX) {
                    middle.DX -= diagonal;
                }

                if (current.DY > previous.DY) {
                    middle.DY += diagonal;
                }
                else if (current.DY < previous.DY) {
                    middle.DY -= diagonal;
                }

                if (previous != middle) {
                    if (!fixedTrace.AddEdge({previous, middle})) {
                        return false;
                    }
                }

                if (middle != current) {
                    if (!fixedTrace.AddEdge({middle, current})) {
                        return false;
                    }
                }
            }
        }

        if (!fixedTrace.AddEdge(DImplementation->edges[i])) {
            return false;
        }
    }

    *this = std::move(fixedTrace);

    return !IsBroken();
}


CCircuitTrace CCircuitTrace::Simplify() const {
    CCircuitTrace simplified;
    simplified.Name(Name());

    if (!DImplementation ||
        DImplementation->edges.empty()) {
        return simplified;
    }

    SCircuitTraceEdge current = DImplementation->edges[0];

    for (std::size_t i = 1;
         i < DImplementation->edges.size(); i++) {

        SCircuitTraceEdge next = DImplementation->edges[i];

        long double dx1 =
            static_cast<long double>(current.DDestination.DX)
            - current.DSource.DX;

        long double dy1 =
            static_cast<long double>(current.DDestination.DY)
            - current.DSource.DY;

        long double dx2 =
            static_cast<long double>(next.DDestination.DX)
            - next.DSource.DX;

        long double dy2 =
            static_cast<long double>(next.DDestination.DY)
            - next.DSource.DY;

        bool connected =
            current.DDestination == next.DSource;

        bool sameLine =
            dx1 * dy2 == dy1 * dx2;

        bool sameDirection =
            dx1 * dx2 + dy1 * dy2 > 0;

        if (connected && sameLine && sameDirection) {
            current.DDestination = next.DDestination;
        } else {
            simplified.AddEdge(current);
            current = next;
        }
    }

    simplified.AddEdge(current);

    return simplified;
}


CCircuitTrace CCircuitTrace::Elaborate() const {
    CCircuitTrace elaborated;
    elaborated.Name(Name());

    if (!DImplementation) {
        return elaborated;
    }

    for (const auto &edge : DImplementation->edges) {

        SCircuitLocation current = edge.DSource;
        SCircuitLocation destination = edge.DDestination;

        while (current != destination) {
            SCircuitLocation next = current;

           if (current.DX < destination.DX) {
    next.DX++;
}
else if (current.DX > destination.DX) {
    next.DX--;
}

if (current.DY < destination.DY) {
    next.DY++;
}
else if (current.DY > destination.DY) {
    next.DY--;
}

            SCircuitTraceEdge newEdge{current, next};
            elaborated.AddEdge(newEdge);

            current = next;
        }
    }

    return elaborated;
}
