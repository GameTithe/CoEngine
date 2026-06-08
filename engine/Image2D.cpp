#include "Image2D.h"
#include "Context.h"
#include "Logger.h"
#include "MappedBuffer.h"

Image2D::Image2D(Context& ctx) : ctx_(ctx)
{
}

Image2D::Image2D(Image2D&& other) noexcept
    : ctx_(other.ctx_), image_(other.image_), memory_(other.memory_), imageView_(other.imageView_),
      format_(other.format_), width_(other.width_), height_(other.height_),
      usageFlags_(other.usageFlags_)
{
    // Reset the moved-from object to a safe state
    other.image_ = VK_NULL_HANDLE;
    other.memory_ = VK_NULL_HANDLE;
    other.imageView_ = VK_NULL_HANDLE;
    other.format_ = VK_FORMAT_UNDEFINED;
    other.width_ = 0;
    other.height_ = 0;
    other.usageFlags_ = 0;
}

Image2D::~Image2D()
{
    cleanup();
}

auto Image2D::image() const -> VkImage
{
    return image_;
}

VkImageView Image2D::view()
{
    return imageView_;
}

auto Image2D::width() const -> uint32_t
{
    return width_;
}

auto Image2D::height() const -> uint32_t
{
    return height_;
}

void Image2D::createFromPixelData(unsigned char* pixelData, int width, int height, int channels,
                                  bool sRGB)
{
    if (pixelData == nullptr) {
        exitWithMessage("Pixel data must not be nullptr for Image creation.");
    }

    if (channels != 4) {
        exitWithMessage("Unsupported number of channels: {}", std::to_string(channels));
    }

    // Determine format based on sRGB flag
    VkFormat format = sRGB ? VK_FORMAT_R8G8B8A8_SRGB : VK_FORMAT_R8G8B8A8_UNORM;

    // Create Vulkan image
    createImage(format, static_cast<uint32_t>(width), static_cast<uint32_t>(height),
                VK_SAMPLE_COUNT_1_BIT, VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                VK_IMAGE_ASPECT_COLOR_BIT, 1, 1, 0, VK_IMAGE_VIEW_TYPE_2D);

    VkDeviceSize uploadSize = width * height * channels * sizeof(unsigned char);

    MappedBuffer stagingBuffer(ctx_);
    stagingBuffer.createStagingBuffer(uploadSize, pixelData);

    // Create command buffer for the copy operation
    CommandBuffer copyCmd = ctx_.createTransferCommandBuffer(VK_COMMAND_BUFFER_LEVEL_PRIMARY, true);

    // Transition image layout to transfer destination optimal
    resourceBinding_.barrierHelper_.transitionTo(copyCmd.handle(), VK_ACCESS_2_TRANSFER_WRITE_BIT,
                                                 VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                                 VK_PIPELINE_STAGE_2_TRANSFER_BIT);

    // Copy data from staging buffer to GPU image
    VkBufferImageCopy bufferCopyRegion = {};
    bufferCopyRegion.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    bufferCopyRegion.imageSubresource.layerCount = 1;
    bufferCopyRegion.imageExtent.width = width;
    bufferCopyRegion.imageExtent.height = height;
    bufferCopyRegion.imageExtent.depth = 1;

    vkCmdCopyBufferToImage(copyCmd.handle(), stagingBuffer.buffer(), image_,
                           VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &bufferCopyRegion);

    resourceBinding_.barrierHelper_.transitionTo(copyCmd.handle(), VK_ACCESS_2_SHADER_READ_BIT,
                                                 VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                                                 VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);

    copyCmd.submitAndWait();
}

void Image2D::createImage(VkFormat format, uint32_t width, uint32_t height,
                          VkSampleCountFlagBits sampleCount, VkImageUsageFlags usage,
                          VkImageAspectFlags aspectMask, uint32_t mipLevels, uint32_t arrayLayers,
                          VkImageCreateFlags flags, VkImageViewType viewType)
{
    if (width == 0 || height == 0) {
        exitWithMessage("Image dimensions must be greater than zero");
    }

    cleanup();

    format_ = format;
    width_ = width;
    height_ = height;
    usageFlags_ |= usage;

    // Create image
    VkImageCreateInfo imageInfo{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    imageInfo.imageType = VK_IMAGE_TYPE_2D;
    imageInfo.format = format_;
    imageInfo.extent.width = width_;
    imageInfo.extent.height = height_;
    imageInfo.extent.depth = 1;
    imageInfo.mipLevels = mipLevels;
    imageInfo.arrayLayers = arrayLayers;
    imageInfo.samples = sampleCount;
    imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    imageInfo.usage = usageFlags_;
    imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    imageInfo.flags = flags;

    check(vkCreateImage(ctx_.device(), &imageInfo, nullptr, &image_));

    // Allocate memory
    VkMemoryRequirements memReqs;
    vkGetImageMemoryRequirements(ctx_.device(), image_, &memReqs);

    VkMemoryAllocateInfo memAllocInfo{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    memAllocInfo.allocationSize = memReqs.size;
    memAllocInfo.memoryTypeIndex =
        ctx_.getMemoryTypeIndex(memReqs.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    check(vkAllocateMemory(ctx_.device(), &memAllocInfo, nullptr, &memory_));
    check(vkBindImageMemory(ctx_.device(), image_, memory_, 0));

    // Create image view
    VkImageViewCreateInfo viewInfo{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    viewInfo.image = image_;
    viewInfo.viewType = viewType;
    viewInfo.format = format_;
    viewInfo.subresourceRange.aspectMask = aspectMask;
    viewInfo.subresourceRange.baseMipLevel = 0;
    viewInfo.subresourceRange.levelCount = mipLevels;
    viewInfo.subresourceRange.baseArrayLayer = 0;
    viewInfo.subresourceRange.layerCount = arrayLayers;

    check(vkCreateImageView(ctx_.device(), &viewInfo, nullptr, &imageView_));

    resourceBinding_.image_ = image_;
    resourceBinding_.imageView_ = imageView_;
    resourceBinding_.descriptorCount_ = 1;
    resourceBinding_.update();
    resourceBinding_.barrierHelper_.update(image_, format, mipLevels, arrayLayers);
}

void Image2D::cleanup()
{
    if (imageView_ != VK_NULL_HANDLE) {
        vkDestroyImageView(ctx_.device(), imageView_, nullptr);
        imageView_ = VK_NULL_HANDLE;
    }
    if (image_ != VK_NULL_HANDLE) {
        // printLog("Cleaning image {:#016x}", reinterpret_cast<uintptr_t>(image_));
        vkDestroyImage(ctx_.device(), image_, nullptr);
        image_ = VK_NULL_HANDLE;
    }
    if (memory_ != VK_NULL_HANDLE) {
        vkFreeMemory(ctx_.device(), memory_, nullptr);
        memory_ = VK_NULL_HANDLE;
    }

    format_ = VK_FORMAT_UNDEFINED;
    width_ = 0;
    height_ = 0;
}
