#pragma once

#include <vulkan/vulkan_core.h>

#define MAX_FRAMES_IN_FLIGHT 2

class Queue {
public:
  Queue() = default;
  Queue(Queue&&) = default;
  Queue& operator=(Queue&&) = default;

  Queue(const Queue&) = delete;
  Queue& operator=(const Queue&) = delete;

  ~Queue() = default;

  void init(VkDevice device, VkSwapchainKHR swapchain, u32 queueFamily, u32 queueIndex, u32 numImages);
  [[nodiscard]] VkQueue getHandle();
  [[nodiscard]] VkResult acquireNextImage(u32* outImageIndex);

  void submitSync(VkCommandBuffer cmdBuf);
  void submitAsync(const VkCommandBuffer* cmdBufs, u32 numCmdBufs, u32 imageIndex);
  void submitAsync(const std::vector<VkCommandBuffer>& cmdBufs, u32 imageIndex);
  [[nodiscard]] VkResult present(u32 imageIndex);
  void waitIdle();
  void destroy();

private:
  VkDevice m_device;
  VkSwapchainKHR m_swapchain;
  VkQueue m_queue;
  VkSemaphore m_imageAvailableSems[MAX_FRAMES_IN_FLIGHT];
  VkFence m_inFlightFences[MAX_FRAMES_IN_FLIGHT];
  std::vector<VkSemaphore> m_renderFinishedSems;
  u32 m_frameIndex;

private:
  void createSyncObjects(u32 numImages);
};

