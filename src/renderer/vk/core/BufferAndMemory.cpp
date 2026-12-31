#include "BufferAndMemory.hpp"

#include "../utils_vk.hpp"

BufferAndMemory::BufferAndMemory(
  VkDevice device,
  const VkPhysicalDeviceMemoryProperties& physDeviceMemProps,
  VkDeviceSize size,
  VkBufferUsageFlags usage,
  VkMemoryPropertyFlags properties
) {
  VkBufferCreateInfo bufCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .size = size,
    .usage = usage,
    .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
    .queueFamilyIndexCount = 0,
    .pQueueFamilyIndices = nullptr,
  };

  VkResult res = vkCreateBuffer(device, &bufCreateInfo, nullptr, &m_buffer);
  CHECK_VK_RESULT(res, "vkCreateBuffer");

  VkMemoryRequirements memReqs{};
  vkGetBufferMemoryRequirements(device, m_buffer, &memReqs);
  m_allocationSize = memReqs.size;

  u32 memTypeIndex = utils::vk::getMemoryTypeIndex(physDeviceMemProps, memReqs.memoryTypeBits, properties);

  VkMemoryAllocateInfo memAllocInfo = {
    .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
    .pNext = nullptr,
    .allocationSize = memReqs.size,
    .memoryTypeIndex = memTypeIndex,
  };

  res = vkAllocateMemory(device, &memAllocInfo, nullptr, &m_mem);
  CHECK_VK_RESULT(res, "vkAllocateMemory");

  res = vkBindBufferMemory(device, m_buffer, m_mem, 0);
  CHECK_VK_RESULT(res, "vkBindBufferMemory");
}

void BufferAndMemory::update(VkDevice device, const void* data, size_t size) {
  void* mem = NULL;

  VkResult res = vkMapMemory(device, m_mem, 0, size, 0, &mem);
  CHECK_VK_RESULT(res, "vkMapMemory");

  memcpy(mem, data, size);
  vkUnmapMemory(device, m_mem);
}

void BufferAndMemory::destroy(VkDevice device) {
  if (m_mem) vkFreeMemory(device, m_mem, NULL);
  if (m_buffer) vkDestroyBuffer(device, m_buffer, NULL);
}

