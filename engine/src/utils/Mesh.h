#ifndef MESH_H
#define MESH_H

#include "GeometryPrimitives.h"
#include "renderer/RHI/GPUBuffer.h"
#include <cstdint>
#include <memory>
#include <vector>

namespace CookEngine {
struct Mesh
{
    std::vector<Vertex> verteces;
    std::vector<uint32_t> indeces;

    bool renderInitilized = false;

    std::unique_ptr<GPUBuffer> vertexBuffer;
    std::unique_ptr<GPUBuffer> indexBuffer;
};

}// namespace CookEngine

#endif