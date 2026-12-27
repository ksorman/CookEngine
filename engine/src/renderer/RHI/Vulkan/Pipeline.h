#ifndef PIPELINE_H
#define PIPELINE_H

#include "VmaUsage.h"

namespace CookEngine {
class Pipeline
{
  public:
    ~Pipeline();
    bool CreatePipeline(VkDevice device, const VkGraphicsPipelineCreateInfo* createInfo);
    void DestroyPipeline();
    bool IsInitialized() const { return m_isInitialized; }
    operator VkPipeline&();

  private:
    VkPipeline m_pipeline;
    VkDevice m_device;

    bool m_isInitialized = false;
};
}// namespace CookEngine

#endif
