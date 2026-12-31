#pragma once

#include <vulkan/vulkan_core.h>

struct BufferAndMemory {
  VkBuffer m_buffer;
  VkDeviceMemory m_mem;
  VkDeviceSize m_allocationSize;

  BufferAndMemory(
    VkDevice device,
    const VkPhysicalDeviceMemoryProperties& physDeviceMemProps,
    VkDeviceSize size,
    VkBufferUsageFlags usage,
    VkMemoryPropertyFlags properties
  );

  void update(VkDevice device, const void* data, size_t size);
  void destroy(VkDevice device);
};

