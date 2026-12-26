#ifndef SHADER_LOADER_H
#define SHADER_LOADER_H

#include "Shader.h"
#include <memory>
#include <slang-com-ptr.h>

namespace CookEngine {
class ShaderLoader
{
  public:
    ShaderLoader() = default;
    explicit ShaderLoader(VkDevice device);
    void Init(VkDevice device);
    std::unique_ptr<Shader> LoadShader(const std::wstring& fileName, const char* entryPointName, ShaderType type);

  private:
    VkDevice m_device = VK_NULL_HANDLE;
    Slang::ComPtr<slang::IGlobalSession> m_globalSession;
};
}// namespace CookEngine
#endif// SHADER_LOADER_H
