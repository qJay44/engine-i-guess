#pragma once

#include <vulkan/vulkan_core.h>

struct BaseImage {
  VkImageLayout m_layout;
  VkFormat m_format;
  bool m_isSwapchainImage;
  const char* m_name = "";

  VkImage m_image = VK_NULL_HANDLE;
  VkImageView m_imageView = VK_NULL_HANDLE;

  void transitionLayout(VkCommandBuffer cmdBuf, VkImageLayout oldImageLayout, VkImageLayout newImageLayout);
  void transitionLayout(VkCommandBuffer cmdBuf, VkImageLayout newImageLayout);

  void destroy(VkDevice device);
};

