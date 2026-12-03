#include "GridGraph.h"
#include "MutableGridGraph.h"
#include <memory>


template <typename T>
struct SGridGraphFactory;

template<>
struct SGridGraphFactory<CGridGraphImpl > {
    static std::unique_ptr<CGraph> Create(
        TGridCoordinate width,
        TGridCoordinate height,
        const SGridConnectionPattern& pattern = {}){
        return std::make_unique<CGridGraphImpl>(width,height,pattern);
    }
};
