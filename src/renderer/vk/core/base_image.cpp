#include "base_image.hpp"

#include "../wrappers_vk.hpp"

void BaseImage::transitionLayout(VkCommandBuffer cmdBuf, VkImageLayout oldImageLayout, VkImageLayout newImageLayout) {
  wrappers::vk::imageMemBarrier2(cmdBuf, m_image, m_format, 1, 1, 0, oldImageLayout, newImageLayout);
  m_layout = newImageLayout;
}

void BaseImage::transitionLayout(VkCommandBuffer cmdBuf, VkImageLayout newImageLayout) {
  transitionLayout(cmdBuf, m_layout, newImageLayout);
}

void BaseImage::destroy(VkDevice device) {
  if (m_imageView != VK_NULL_HANDLE) vkDestroyImageView(device, m_imageView, nullptr);
  m_imageView = VK_NULL_HANDLE;

  if (!m_isSwapchainImage) {
    if (m_image != VK_NULL_HANDLE) vkDestroyImage(device, m_image, nullptr);
    m_image = VK_NULL_HANDLE;
  }
}

