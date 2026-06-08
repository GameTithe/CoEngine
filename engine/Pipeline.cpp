#include "Pipeline.h"

void Pipeline::cleanup()
{
    if (pipeline_ != VK_NULL_HANDLE) {
        vkDestroyPipeline(ctx_.device(), pipeline_, nullptr);
        pipeline_ = VK_NULL_HANDLE;
    }
    if (pipelineLayout_ != VK_NULL_HANDLE) {
        vkDestroyPipelineLayout(ctx_.device(), pipelineLayout_, nullptr);
        pipelineLayout_ = VK_NULL_HANDLE;
    }

    // Do not cleanup descriptorSetLayouts here
}

void Pipeline::createByName(string pipelineName, optional<VkFormat> outColorFormat,
                            optional<VkFormat> depthFormat,
                            optional<VkSampleCountFlagBits> msaaSamples)
{
    name_ = pipelineName;

    if (name_ != "gui") {
        exitWithMessage("Pipeline name not available: {}", pipelineName);
    }

    if (!outColorFormat.has_value()) {
        exitWithMessage("outColorFormat required for {}", name_);
    }

    createCommon();
    createGui(outColorFormat.value());
}

VkPipeline Pipeline::pipeline() const
{
    return pipeline_;
}

VkPipelineLayout Pipeline::pipelineLayout() const
{
    return pipelineLayout_;
}

ShaderManager& Pipeline::shaderManager()
{
    return shaderManager_;
}

void Pipeline::createCommon()
{
    cleanup();

    vector<VkDescriptorSetLayout> layouts = ctx_.descriptorPool().layoutsForPipeline(name_);
    VkPushConstantRange pushConstantRanges = shaderManager_.pushConstantsRange(name_);

    VkPipelineLayoutCreateInfo pipelineLayoutCI{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
    pipelineLayoutCI.setLayoutCount = uint32_t(layouts.size());
    pipelineLayoutCI.pSetLayouts = layouts.data();
    pipelineLayoutCI.pushConstantRangeCount = (pushConstantRanges.size > 0) ? 1 : 0;
    pipelineLayoutCI.pPushConstantRanges =
        (pushConstantRanges.size > 0) ? &pushConstantRanges : nullptr;
    check(vkCreatePipelineLayout(ctx_.device(), &pipelineLayoutCI, nullptr, &pipelineLayout_));

    // printLog("pipelineLayout 0x{:x}", reinterpret_cast<uintptr_t>(pipelineLayout_));
}
