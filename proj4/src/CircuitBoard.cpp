#include "CircuitBoard.h"

struct CCircuitBoard::SImplementation {
    CCircuitNetlist netlist;
    std::vector<CCircuitLayer> layers;
    std::size_t perimeter = 10;
};

CCircuitBoard::CCircuitBoard()
    : DImplemenetation(std::make_unique<SImplementation>()) {
}


CCircuitBoard::CCircuitBoard(const CCircuitBoard &board)
    : DImplemenetation(
        std::make_unique<SImplementation>(*board.DImplemenetation)) {
}

// Move constructor
CCircuitBoard::CCircuitBoard(CCircuitBoard &&board) = default;

// Destructor
CCircuitBoard::~CCircuitBoard() = default;

// Copy assignment
CCircuitBoard &CCircuitBoard::operator=(const CCircuitBoard &board) {
    if (this != &board) {
        DImplemenetation =
            std::make_unique<SImplementation>(*board.DImplemenetation);
    }

    return *this;
}

// Move assignment
CCircuitBoard &CCircuitBoard::operator=(CCircuitBoard &&board) noexcept = default;


TLayerCoordinate CCircuitBoard::LayerCount() const {
    return DImplemenetation->layers.size();
}

std::size_t CCircuitBoard::Perimeter() const {
    return DImplemenetation->perimeter;
}

std::size_t CCircuitBoard::Perimeter(std::size_t perimeter) {
    DImplemenetation->perimeter = perimeter;
    return DImplemenetation->perimeter;
}

bool CCircuitBoard::Layer(
    TLayerCoordinate index,
    CCircuitLayer &layer) const {

    if (index >= DImplemenetation->layers.size()) {
        return false;
    }

    layer = DImplemenetation->layers[index];
    return true;
}

const CCircuitNetlist &CCircuitBoard::Netlist() const {
    return DImplemenetation->netlist;
}

SCircuitLocation CCircuitBoard::Dimensions() const {
    SCircuitLocation dimensions{0, 0};

    const CCircuitNetlist &netlist = DImplemenetation->netlist;

    for (std::size_t i = 0; i < netlist.CircuitCount(); i++) {
        for (std::size_t j = 0; j < netlist.PinCount(i); j++) {
            SCircuitLocation location;

            if (netlist.PinLocation(i, j, location)) {
                if (location.DX > dimensions.DX) {
                    dimensions.DX = location.DX;
                }

                if (location.DY > dimensions.DY) {
                    dimensions.DY = location.DY;
                }
            }
        }
    }

    dimensions.DX += DImplemenetation->perimeter;
    dimensions.DY += DImplemenetation->perimeter;

    return dimensions;
}

CCircuitBoard CCircuitBoard::CreateBoardFromNetlistAndLayers(
    const CCircuitNetlist &netlist,
    const std::vector<CCircuitLayer> &layers) {

    CCircuitBoard board;

    board.DImplemenetation->netlist = netlist;
    board.DImplemenetation->layers = layers;

    return board;
}


CCircuitBoard CCircuitBoard::CreateBoardFromNetlist(
    const CCircuitNetlist &netlist) {

    CCircuitBoard board;
    board.DImplemenetation->netlist = netlist;

    for (std::size_t i = 0; i < netlist.CircuitCount(); i++) {
        TCircuitName name;

        if (!netlist.CircuitName(i, name)) {
            continue;
        }

        CCircuitLayer layer;
        CCircuitNet net;
        net.Name(name);

        for (std::size_t j = 0; j < netlist.PinCount(i); j++) {
            SCircuitLocation location;

            if (netlist.PinLocation(i, j, location)) {
                net.AddPinLocation(location);
            }
        }

        layer.AddCircuitNet(net);
        board.DImplemenetation->layers.push_back(layer);
    }

    return board;
}


// Create connected traces for every circuit.
// Each circuit initially receives its own layer.
bool CCircuitBoard::CreateLayerNets() {

    const CCircuitNetlist &netlist = DImplemenetation->netlist;

    if (netlist.CircuitCount() == 0) {
        return false;
    }

    std::vector<CCircuitLayer> newLayers;

    for (std::size_t i = 0; i < netlist.CircuitCount(); i++) {
        TCircuitName name;

        if (!netlist.CircuitName(i, name)) {
            return false;
        }

        CCircuitNet net;
        net.Name(name);

        std::vector<SCircuitLocation> pins;

        for (std::size_t j = 0; j < netlist.PinCount(i); j++) {
            SCircuitLocation location;

            if (!netlist.PinLocation(i, j, location)) {
                return false;
            }

            if (!net.AddPinLocation(location)) {
                return false;
            }

            pins.push_back(location);
        }

        // Connect consecutive pins with traces.
        for (std::size_t j = 1; j < pins.size(); j++) {
            CCircuitTrace trace;
            trace.Name(name);

            SCircuitTraceEdge edge{pins[j - 1], pins[j]};

            if (!trace.AddEdge(edge)) {
                return false;
            }

            if (!net.AddTrace(trace)) {
                return false;
            }
        }

        CCircuitLayer layer;

        if (!layer.AddCircuitNet(net)) {
            return false;
        }

        newLayers.push_back(layer);
    }

    // Replace previous routing only after successful creation.
    DImplemenetation->layers = std::move(newLayers);

    return true;
}



bool CCircuitBoard::MinimizeLayers() {

    auto &layers = DImplemenetation->layers;

    if (layers.empty()) {
        return false;
    }

    std::size_t count = layers.size();

    std::vector<std::vector<bool>> compatible(
        count, std::vector<bool>(count, true));


    for (std::size_t i = 0; i < count; i++) {
        for (std::size_t j = i + 1; j < count; j++) {
            bool canMerge = layers[i].CanMergeWith(layers[j]);

            compatible[i][j] = canMerge;
            compatible[j][i] = canMerge;
        }
    }

    std::size_t i = 0;

    while (i < layers.size()) {
        bool merged = false;

        for (std::size_t j = i + 1; j < layers.size(); j++) {

     
            if (!compatible[i][j]) {
                continue;
            }

            CCircuitLayer candidate = layers[i];
            bool valid = true;

            for (std::size_t k = 0; k < layers[j].NetCount(); k++) {
                CCircuitNet net;

                if (!layers[j].CircuitNet(k, net) ||
                    !candidate.AddCircuitNet(net, false)) {
                    valid = false;
                    break;
                }
            }

            if (!valid) {
                continue;
            }

 
            for (std::size_t k = 0; k < layers.size(); k++) {
                if (k == i || k == j) {
                    continue;
                }

                bool canMerge =
                    compatible[i][k] && compatible[j][k];

                compatible[i][k] = canMerge;
                compatible[k][i] = canMerge;
            }

            
            layers[i] = std::move(candidate);
            layers.erase(layers.begin() + j);

            
            compatible.erase(compatible.begin() + j);

            for (auto &row : compatible) {
                row.erase(row.begin() + j);
            }

            merged = true;
            break;
        }

        if (!merged) {
            i++;
        }
    }

    return true;
}



// Try alternative L-shaped routes so that more nets
// can share layers without crossing.
bool CCircuitBoard::RerouteAndOptimizeLayers() {

    auto &layers = DImplemenetation->layers;

    if (layers.empty()) {
        return false;
    }

    // First merge layers that are already compatible.
    if (!MinimizeLayers()) {
        return false;
    }

    bool improved = true;

    while (improved) {
        improved = false;

        for (std::size_t source = 0;
             source < layers.size() && !improved;
             source++) {

            // This first-pass optimizer moves single-net layers.
            if (layers[source].NetCount() != 1) {
                continue;
            }

            CCircuitNet original;

            if (!layers[source].CircuitNet(0, original)) {
                continue;
            }

            std::vector<SCircuitLocation> pins;

            for (std::size_t p = 0; p < original.PinCount(); p++) {
                SCircuitLocation location;

                if (!original.PinLocation(p, location)) {
                    return false;
                }

                pins.push_back(location);
            }

            for (std::size_t target = 0;
                 target < layers.size() && !improved;
                 target++) {

                if (target == source) {
                    continue;
                }

                // Try horizontal-first and vertical-first routes.
                for (int option = 0; option < 2; option++) {
                    CCircuitNet rerouted;
                    rerouted.Name(original.Name());

                    bool valid = true;

                    for (const auto &pin : pins) {
                        if (!rerouted.AddPinLocation(pin)) {
                            valid = false;
                            break;
                        }
                    }

                    if (!valid) {
                        continue;
                    }

                    for (std::size_t p = 1; p < pins.size(); p++) {
                        SCircuitLocation a = pins[p - 1];
                        SCircuitLocation b = pins[p];

                        SCircuitLocation middle;

                        if (option == 0) {
                            middle = {b.DX, a.DY};
                        }
                        else {
                            middle = {a.DX, b.DY};
                        }

                        CCircuitTrace trace;
                        trace.Name(original.Name());

                        if (a != middle) {
                            if (!trace.AddEdge({a, middle})) {
                                valid = false;
                                break;
                            }
                        }

                        if (middle != b) {
                            if (!trace.AddEdge({middle, b})) {
                                valid = false;
                                break;
                            }
                        }

                        if (trace.EdgeCount() > 0 &&
                            !rerouted.AddTrace(trace)) {
                            valid = false;
                            break;
                        }
                    }

                    if (!valid) {
                        continue;
                    }

                    // Test the rerouted net on the target layer.
                    CCircuitLayer candidate = layers[target];

                    if (!candidate.AddCircuitNet(rerouted, false)) {
                        continue;
                    }

                    std::vector<std::pair<TCircuitName, TCircuitName>>
                        shortedNets;
                    std::vector<TCircuitName> brokenNets;

                    if (candidate.GetShortedNets(shortedNets) ||
                        candidate.GetBrokenNets(brokenNets)) {
                        continue;
                    }

                    // Successful reroute: remove the old layer.
                    layers[target] = std::move(candidate);
                    layers.erase(layers.begin() + source);

                    improved = true;
                    break;
                }
            }
        }
    }

    return true;
}
