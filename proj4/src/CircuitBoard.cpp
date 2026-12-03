#include "CircuitBoard.h"

struct CCircuitBoard::SImplementation {
    CCircuitNetlist netlist;
    std::vector<CCircuitLayer> layers;
    std::size_t perimeter = 10;
};

CCircuitBoard::CCircuitBoard()
    : DImplemenetation(std::make_unique<SImplementation>()) {
}

// Copy constructor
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