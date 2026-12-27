#ifndef RHI_BUFFER_H
#define RHI_BUFFER_H

#include "Vulkan/VmaUsage.h"

namespace CookEngine {

    struct RHIBuffer{
        VkBuffer buffer;
        VmaAllocation bufferAllocation;
    };

}

#endif 