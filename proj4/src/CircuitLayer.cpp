#include "CircuitLayer.h"
#include <algorithm>

static bool EdgesIntersect(
    const SCircuitTraceEdge &a,
    const SCircuitTraceEdge &b) {

    // Case 1: The edges share an endpoint
    if (a.DSource == b.DSource ||
        a.DSource == b.DDestination ||
        a.DDestination == b.DSource ||
        a.DDestination == b.DDestination) {
        return true;
    }

    // Case 2: Both edges are diagonal
    bool diagonalA =
        a.DSource.DX != a.DDestination.DX &&
        a.DSource.DY != a.DDestination.DY;

    bool diagonalB =
        b.DSource.DX != b.DDestination.DX &&
        b.DSource.DY != b.DDestination.DY;

    if (!diagonalA || !diagonalB) {
        return false;
    }

    // Check whether they occupy the same grid square
    bool sameSquare =
        std::min(a.DSource.DX, a.DDestination.DX) ==
        std::min(b.DSource.DX, b.DDestination.DX) &&
        std::max(a.DSource.DX, a.DDestination.DX) ==
        std::max(b.DSource.DX, b.DDestination.DX) &&
        std::min(a.DSource.DY, a.DDestination.DY) ==
        std::min(b.DSource.DY, b.DDestination.DY) &&
        std::max(a.DSource.DY, a.DDestination.DY) ==
        std::max(b.DSource.DY, b.DDestination.DY);

    return sameSquare;
}

struct CCircuitLayer::SImplementation {
    std::vector<CCircuitNet> nets;
};

CCircuitLayer::CCircuitLayer()
    : DImplementation(std::make_unique<SImplementation>()) {
}

// Copy constructor
CCircuitLayer::CCircuitLayer(const CCircuitLayer &layer)
    : DImplementation(
        std::make_unique<SImplementation>(*layer.DImplementation)) {
}

// Move constructor
CCircuitLayer::CCircuitLayer(CCircuitLayer &&layer) noexcept = default;

// Destructor
CCircuitLayer::~CCircuitLayer() = default;

// Copy assignment operator
CCircuitLayer &CCircuitLayer::operator=(const CCircuitLayer &layer) {
    if (this != &layer) {
        DImplementation =
            std::make_unique<SImplementation>(*layer.DImplementation);
    }

    return *this;
}

// Move assignment operator
CCircuitLayer &CCircuitLayer::operator=(CCircuitLayer &&layer) noexcept = default;


std::size_t CCircuitLayer::PinCount() const {
    std::size_t total = 0;

    for (const auto &net : DImplementation->nets) {
        total += net.PinCount();
    }

    return total;
}

bool CCircuitLayer::PinLocation(
    std::size_t index,
    SCircuitLocation &location) const {

    for (const auto &net : DImplementation->nets) {

        if (index < net.PinCount()) {
            return net.PinLocation(index, location);
        }

        index -= net.PinCount();
    }

    return false;
}

bool CCircuitLayer::AddCircuitNet(
    const CCircuitNet &net,
    bool allowmerge) {

    // Search for a net with the same name
    for (auto &existingNet : DImplementation->nets) {


        if (existingNet.Name() != net.Name()) {
            continue;
        }

        // Same name, but merging is not allowed
        if (!allowmerge) {
            return false;
        }

        //make copy
        CCircuitNet merged = existingNet;

        // Add pins from the incoming net
        for (std::size_t i = 0; i < net.PinCount(); i++) {
            SCircuitLocation location;

            if (net.PinLocation(i, location)) {

                bool duplicate = false;

                for (std::size_t j = 0; j < merged.PinCount(); j++) {
                    SCircuitLocation current;

                    if (merged.PinLocation(j, current) &&
                        current.DX == location.DX &&
                        current.DY == location.DY) {
                        duplicate = true;
                        break;
                    }
                }

                if (!duplicate) {
                    if (!merged.AddPinLocation(location)) {
                        return false;
                    }
                }
            }
        }

        // Add traces from the incoming net
        for (std::size_t i = 0; i < net.TraceCount(); i++) {
            CCircuitTrace trace;

            if (!net.Trace(i, trace)) {
                return false;
            }

            if (!merged.AddTrace(trace)) {
                return false;
            }
        }

        existingNet = merged;
        return true;
    }

    // No existing net with the same name
    DImplementation->nets.push_back(net);
    return true;
}

bool CCircuitLayer::GetShortedNets(
    std::vector<std::pair<TCircuitName, TCircuitName>> &nets
) const {

    nets.clear();

    for (std::size_t i = 0; i < DImplementation->nets.size(); i++) {
        for (std::size_t j = i + 1; j < DImplementation->nets.size(); j++) {

            const CCircuitNet &netA = DImplementation->nets[i];
            const CCircuitNet &netB = DImplementation->nets[j];
            bool shorted = false;

            for (std::size_t a = 0; a < netA.TraceCount(); a++) {
                CCircuitTrace traceA;

                if (!netA.Trace(a, traceA)) {
                    continue;
                }

                for (std::size_t b = 0; b < netB.TraceCount(); b++) {
                    CCircuitTrace traceB;

                    if (!netB.Trace(b, traceB)) {
                        continue;
                    }

                CCircuitTrace expandedA = traceA.Elaborate();
                CCircuitTrace expandedB = traceB.Elaborate();

        for (std::size_t x = 0; x < expandedA.EdgeCount(); x++) {
    SCircuitTraceEdge edgeA;

    if (!expandedA.Edge(x, edgeA)) {
        continue;
    }

    for (std::size_t y = 0; y < expandedB.EdgeCount(); y++) {
        SCircuitTraceEdge edgeB;

        if (!expandedB.Edge(y, edgeB)) {
            continue;
        }

        if (EdgesIntersect(edgeA, edgeB)) {
            shorted = true;
            break;
        }
    }

    if (shorted) {
        break;
    }
}

            if (shorted) {
                break;
            }

        } // End of b loop

        if (shorted) {
            break;
        }

    } // End of a loop

    if (shorted) {
        nets.push_back({netA.Name(), netB.Name()});
    }

} // End of j loop
} // End of i loop

return !nets.empty();
}

std::size_t CCircuitLayer::NetCount() const {
    return DImplementation->nets.size();
}

bool CCircuitLayer::CircuitNet(
    std::size_t index,
    CCircuitNet &net) const {

    if (index >= DImplementation->nets.size()) {
        return false;
    }

    net = DImplementation->nets[index];
    return true;
}

bool CCircuitLayer::CircuitNet(
    const TCircuitName &name,
    CCircuitNet &net) const {

    for (const auto &existing : DImplementation->nets) {
        if (existing.Name() == name) {
            net = existing;
            return true;
        }
    }

    return false;
}

bool CCircuitLayer::PinLocations(
    const TCircuitName &name,
    std::vector<SCircuitLocation> &locations) const {

    for (const auto &net : DImplementation->nets) {
        if (net.Name() == name) {
            locations.clear();

            for (std::size_t i = 0; i < net.PinCount(); i++) {
                SCircuitLocation location;

                if (!net.PinLocation(i, location)) {
                    return false;
                }

                locations.push_back(location);
            }

            return true;
        }
    }

    return false;
}

bool CCircuitLayer::AddPin(
    const TCircuitName &name,
    const SCircuitLocation &location) {

    
    for (const auto &net : DImplementation->nets) {
        for (std::size_t i = 0; i < net.PinCount(); i++) {
            SCircuitLocation existing;

            if (net.PinLocation(i, existing) &&
                existing.DX == location.DX &&
                existing.DY == location.DY) {
                return false;
            }
        }
    }

    
    for (auto &net : DImplementation->nets) {
        if (net.Name() == name) {
            return net.AddPinLocation(location);
        }
    }

    
    CCircuitNet newNet;
    newNet.Name(name);

    if (!newNet.AddPinLocation(location)) {
        return false;
    }

    DImplementation->nets.push_back(newNet);
    return true;
}

bool CCircuitLayer::GetBrokenNets(
    std::vector<TCircuitName> &nets) const {

    nets.clear();

    for (const auto &net : DImplementation->nets) {

        if (net.PinCount() <= 1) {
            continue;
        }

        std::vector<SCircuitLocation> reached;
        SCircuitLocation first;

        if (!net.PinLocation(0, first)) {
            continue;
        }

        reached.push_back(first);

     
        std::vector<SCircuitTraceEdge> edges;

        for (std::size_t i = 0; i < net.TraceCount(); i++) {
            CCircuitTrace trace;

            if (!net.Trace(i, trace)) {
                continue;
            }

            CCircuitTrace expanded = trace.Elaborate();

            for (std::size_t j = 0; j < expanded.EdgeCount(); j++) {
                SCircuitTraceEdge edge;

                if (expanded.Edge(j, edge)) {
                    edges.push_back(edge);
                }
            }
        }

        
        for (std::size_t i = 0; i < reached.size(); i++) {

            for (const auto &edge : edges) {

                SCircuitLocation next;
                bool connected = false;

                if (edge.DSource == reached[i]) {
                    next = edge.DDestination;
                    connected = true;
                }
                else if (edge.DDestination == reached[i]) {
                    next = edge.DSource;
                    connected = true;
                }

                if (!connected) {
                    continue;
                }

                bool alreadyReached = false;

                for (const auto &location : reached) {
                    if (location == next) {
                        alreadyReached = true;
                        break;
                    }
                }

                if (!alreadyReached) {
                    reached.push_back(next);
                }
            }
        }

        bool broken = false;

        for (std::size_t i = 0; i < net.PinCount(); i++) {
            SCircuitLocation pin;

            if (!net.PinLocation(i, pin)) {
                continue;
            }

            bool found = false;

            for (const auto &location : reached) {
                if (location == pin) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                broken = true;
                break;
            }
        }

        if (broken) {
            nets.push_back(net.Name());
        }
    }

    return !nets.empty();
}