#pragma once

#include "ShaderManager.h"
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <span>
#include <array>
#include <functional>
#include <optional>

using namespace std;

class Pipeline
{
  public:
    Pipeline(Context& ctx, ShaderManager& shaderManager) : ctx_(ctx), shaderManager_(shaderManager)
    {
    }

    Pipeline(Context& ctx, ShaderManager& shaderManager, string pipelineName,
             VkFormat outColorFormat)
        : ctx_(ctx), shaderManager_(shaderManager)
    {
        createByName(pipelineName, outColorFormat);
    }

    Pipeline(Pipeline&& other) noexcept
        : ctx_(other.ctx_), name_(std::move(other.name_)), pipelineLayout_(other.pipelineLayout_),
          pipeline_(other.pipeline_), shaderManager_(other.shaderManager_)
    {
        other.pipelineLayout_ = VK_NULL_HANDLE;
        other.pipeline_ = VK_NULL_HANDLE;
    }

    Pipeline& operator=(Pipeline&& other) noexcept
    {
        if (this != &other) {
            cleanup();
            name_ = std::move(other.name_);
            pipelineLayout_ = other.pipelineLayout_;
            pipeline_ = other.pipeline_;
            other.pipelineLayout_ = VK_NULL_HANDLE;
            other.pipeline_ = VK_NULL_HANDLE;
            other.name_.clear();
        }
        return *this;
    }

    Pipeline(const Pipeline&) = delete;
    Pipeline& operator=(const Pipeline&) = delete;

    ~Pipeline()
    {
        cleanup();
    }

    void cleanup();
    void createByName(string pipelineName, optional<VkFormat> outColorFormat = nullopt,
                       optional<VkFormat> depthFormat = nullopt,
                       optional<VkSampleCountFlagBits> msaaSamples = nullopt);
    void createCommon();
    void createGui(VkFormat outColorFormat);

    auto pipeline() const -> VkPipeline;
    auto pipelineLayout() const -> VkPipelineLayout;
    auto shaderManager() -> ShaderManager&;

  private:
    Context& ctx_;
    ShaderManager& shaderManager_;

    VkPipelineLayout pipelineLayout_{VK_NULL_HANDLE};
    VkPipeline pipeline_{VK_NULL_HANDLE};

    string name_{};
};
