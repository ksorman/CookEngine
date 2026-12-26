#include "ShaderLoader.h"
#include "spdlog/spdlog.h"
#include <filesystem>
#include <string_view>

namespace CookEngine {

ShaderLoader::ShaderLoader(VkDevice device)
{
    Init(device);
}

void ShaderLoader::Init(VkDevice device)
{
    m_device = device;
    if (SLANG_FAILED(slang::createGlobalSession(m_globalSession.writeRef()))) {
        spdlog::error("[ShaderLoader] Could not initialize Slang");
    }
}

std::unique_ptr<Shader>
  ShaderLoader::LoadShader(const std::wstring& fileName, const char* entryPointName, ShaderType type)
{
    if (!m_globalSession || m_device == VK_NULL_HANDLE) {
        spdlog::error("[ShaderLoader] Must be initialized before loading shaders");
        return nullptr;
    }

    const auto utf8Path = std::filesystem::path(fileName).u8string();
    const auto shaderPath = reinterpret_cast<const char*>(utf8Path.c_str());
    if (!entryPointName || !*entryPointName) {
        spdlog::error("[ShaderLoader] Missing entry point name for '{}'", shaderPath);
        return nullptr;
    }

    SlangStage slangStage;
    VkShaderStageFlagBits vulkanStage;
    switch (type) {
    case ShaderType::VERTEX:
        slangStage = SLANG_STAGE_VERTEX;
        vulkanStage = VK_SHADER_STAGE_VERTEX_BIT;
        break;
    case ShaderType::FRAGMENT:
        slangStage = SLANG_STAGE_FRAGMENT;
        vulkanStage = VK_SHADER_STAGE_FRAGMENT_BIT;
        break;
    default:
        spdlog::error("[ShaderLoader] Unsupported shader type for '{}'", shaderPath);
        return nullptr;
    }

    spdlog::info("[ShaderLoader] Compile Slang shader '{}' entry point '{}'", shaderPath, entryPointName);

    // The SDK's direct SPIR-V backend requires 1.3. Vulkan 1.0 uses SPIR-V 1.0.
    slang::CompilerOptionEntry viaGlsl{ slang::CompilerOptionName::EmitSpirvViaGLSL,
        { slang::CompilerOptionValueKind::Int, 1 } };
    slang::TargetDesc target{};
    target.format = SLANG_SPIRV;
    target.profile = m_globalSession->findProfile("spirv_1_0");
    target.compilerOptionEntries = &viaGlsl;
    target.compilerOptionEntryCount = 1;

    // A new session reads the shader from disk on each load.
    slang::CompilerOptionEntry useEntryPointName{ slang::CompilerOptionName::VulkanUseEntryPointName,
        { slang::CompilerOptionValueKind::Int, 1 } };
    slang::SessionDesc sessionDesc{};
    sessionDesc.targets = &target;
    sessionDesc.targetCount = 1;
    sessionDesc.compilerOptionEntries = &useEntryPointName;
    sessionDesc.compilerOptionEntryCount = 1;
    Slang::ComPtr<slang::ISession> session;
    if (SLANG_FAILED(m_globalSession->createSession(sessionDesc, session.writeRef()))) {
        spdlog::error("[ShaderLoader] Could not create a Slang session for '{}'", shaderPath);
        return nullptr;
    }

    Slang::ComPtr<slang::IBlob> diagnostics;
    const auto logCompilationError = [&] {
        const auto message = diagnostics ? std::string_view(static_cast<const char*>(diagnostics->getBufferPointer()),
                                             diagnostics->getBufferSize())
                                         : std::string_view("Slang did not provide diagnostics");
        spdlog::error(
          "[ShaderLoader] Compilation failed for '{}' entry point '{}': {}", shaderPath, entryPointName, message);
    };

    auto* module = session->loadModule(shaderPath, diagnostics.writeRef());
    if (!module) {
        logCompilationError();
        return nullptr;
    }

    Slang::ComPtr<slang::IEntryPoint> entryPoint;
    if (SLANG_FAILED(
          module->findAndCheckEntryPoint(entryPointName, slangStage, entryPoint.writeRef(), diagnostics.writeRef()))) {
        logCompilationError();
        return nullptr;
    }

    Slang::ComPtr<slang::IComponentType> linked;
    if (SLANG_FAILED(entryPoint->link(linked.writeRef(), diagnostics.writeRef()))) {
        logCompilationError();
        return nullptr;
    }

    auto* layout = linked->getLayout(0, diagnostics.writeRef());
    if (!layout) {
        logCompilationError();
        return nullptr;
    }

    // Slang can use the stage declared by a [shader] attribute instead of the requested stage.
    auto* entryLayout = layout->getEntryPointByIndex(0);
    if (!entryLayout || entryLayout->getStage() != slangStage) {
        spdlog::error("[ShaderLoader] Entry point '{}' in '{}' does not match the requested shader stage",
          entryPointName,
          shaderPath);
        return nullptr;
    }

    Slang::ComPtr<slang::IBlob> code;
    if (SLANG_FAILED(linked->getEntryPointCode(0, 0, code.writeRef(), diagnostics.writeRef()))) {
        logCompilationError();
        return nullptr;
    }
    if (!code || code->getBufferSize() == 0 || code->getBufferSize() % sizeof(uint32_t) != 0) {
        spdlog::error("[ShaderLoader] Invalid SPIR-V size for '{}'", shaderPath);
        return nullptr;
    }

    auto shader =
      std::make_unique<Shader>(m_device, vulkanStage, entryPointName, code->getBufferPointer(), code->getBufferSize());
    if (shader->GetShaderModul() == VK_NULL_HANDLE) {
        spdlog::error("[ShaderLoader] Could not load SPIR-V for '{}'", shaderPath);
        return nullptr;
    }
    return shader;
}
}// namespace CookEngine
