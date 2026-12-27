#ifndef SHADER_H
#define SHADER_H

#include <cstddef>
#include <string>
#include <string_view>

#include "RHI/Vulkan/VmaUsage.h"

namespace CookEngine {

enum class ShaderType {
    UNKNOWN = 0,
    VERTEX = 1,
    FRAGMENT = 2,
};

class Shader
{
  public:
    Shader(VkDevice device,
      VkShaderStageFlagBits stage,
      std::string_view entryPointName,
      const void* shaderBlobPtr,
      size_t shaderBlobSize);
    ~Shader();

    VkShaderModule GetShaderModul() const;
    operator VkShaderModule() const;
    VkPipelineShaderStageCreateInfo GetPiplineShaderStageCreateInfo() const;
    operator VkPipelineShaderStageCreateInfo() const;

  private:
    VkDevice m_device = VK_NULL_HANDLE;
    VkShaderModule m_shaderModule = VK_NULL_HANDLE;
    const VkShaderStageFlagBits m_stage;
    const std::string m_entryPointName;
};
}// namespace CookEngine

#endif// SHADER_H
