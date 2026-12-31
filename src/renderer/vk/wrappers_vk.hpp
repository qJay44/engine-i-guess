#pragma once

#include "vulkan/vulkan_core.h"

namespace wrappers::vk {

void beginCommandBuffer(VkCommandBuffer commandBuffer, VkCommandBufferUsageFlags usageFlags);
void endCommandBuffer(VkCommandBuffer commandBuffer, const char* errMsg = "vkEndCommandBuffer");
VkSemaphore createSemaphore(VkDevice device);

void imageMemBarrier(
  VkCommandBuffer cmdBuf,
  VkImage image,
  VkFormat format,
  u32 layerCount,
  u32 mipLevels,
  u32 baseMipLevel,
  VkImageLayout oldLayout,
  VkImageLayout newLayout
);

void imageMemBarrier2(
  VkCommandBuffer cmdBuf,
  VkImage image,
  VkFormat format,
  u32 layerCount,
  u32 mipLevels,
  u32 baseMipLevel,
  VkImageLayout oldLayout,
  VkImageLayout newLayout
);

VkImageView createImageView(
  VkDevice device,
  u32 mipLevels,
  const struct TextureDescriptor& desc
);

VkSampler createTextureSampler(
  VkDevice device,
  const struct TextureDescriptor& desc
);

} // namespace wrappers::vk

