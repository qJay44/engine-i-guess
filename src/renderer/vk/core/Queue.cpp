#include "Queue.hpp"
#include "renderer/vk/wrappers_vk.hpp"
#include "renderer/vk/utils_vk.hpp"

void Queue::init(
  VkDevice device,
  VkSwapchainKHR swapchain,
  u32 queueFamily,
  u32 queueIndex,
  u32 numImages
) {
  m_device = device,
  m_swapchain = swapchain,

  vkGetDeviceQueue(device, queueFamily, queueIndex, &m_queue);
  LOG_DEBUG("Queue acquired");
  createSyncObjects(numImages);
}

VkQueue Queue::getHandle() {
  return m_queue;
}

VkResult Queue::acquireNextImage(u32* outImageIndex) {
  vkWaitForFences(m_device, 1, &m_inFlightFences[m_frameIndex], VK_TRUE, UINT64_MAX);

  return vkAcquireNextImageKHR(
    m_device,
    m_swapchain,
    UINT64_MAX,
    m_imageAvailableSems[m_frameIndex],
    VK_NULL_HANDLE,
    outImageIndex
  );
}

void Queue::submitSync(VkCommandBuffer cmdBuf) {
  VkSubmitInfo submitInfo = {
    .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
    .pNext = nullptr,
    .waitSemaphoreCount = 0,
    .pWaitSemaphores = VK_NULL_HANDLE,
    .pWaitDstStageMask = VK_NULL_HANDLE,
    .commandBufferCount = 1,
    .pCommandBuffers = &cmdBuf,
    .signalSemaphoreCount = 0,
    .pSignalSemaphores = VK_NULL_HANDLE,
  };

  VkResult res = vkQueueSubmit(m_queue, 1, &submitInfo, NULL);
  CHECK_VK_RESULT(res, "vkQueueSubmit");
}

void Queue::submitAsync(const VkCommandBuffer* cmdBufs, u32 numCmdBufs, u32 imageIndex) {
  VkPipelineStageFlags waitFlags = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;

  VkSubmitInfo submitInfo = {
    .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
    .pNext = nullptr,
    .waitSemaphoreCount = 1,
    .pWaitSemaphores = &m_imageAvailableSems[m_frameIndex],
    .pWaitDstStageMask = &waitFlags,
    .commandBufferCount = numCmdBufs,
    .pCommandBuffers = cmdBufs,
    .signalSemaphoreCount = 1,
    .pSignalSemaphores = &m_renderFinishedSems[imageIndex],
  };

  vkResetFences(m_device, 1, &m_inFlightFences[m_frameIndex]);
  VkResult res = vkQueueSubmit(m_queue, 1, &submitInfo, m_inFlightFences[m_frameIndex]);
  CHECK_VK_RESULT(res, "vkQueueSubmit");
}

void Queue::submitAsync(const std::vector<VkCommandBuffer>& cmdBufs, u32 imageIndex) {
  submitAsync(cmdBufs.data(), cmdBufs.size(), imageIndex);
}

VkResult Queue::present(u32 imageIndex) {
  VkPresentInfoKHR presentInfo = {
    .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
    .pNext = nullptr,
    .waitSemaphoreCount = 1,
    .pWaitSemaphores = &m_renderFinishedSems[imageIndex],
    .swapchainCount = 1,
    .pSwapchains = &m_swapchain,
    .pImageIndices = &imageIndex,
    .pResults = nullptr,
  };

  m_frameIndex = (m_frameIndex + 1) % MAX_FRAMES_IN_FLIGHT;

  return vkQueuePresentKHR(m_queue, &presentInfo);
}

void Queue::waitIdle() {
  vkQueueWaitIdle(m_queue);
}

void Queue::destroy() {
  for (u32 i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    vkDestroySemaphore(m_device, m_imageAvailableSems[i], NULL);
    vkDestroyFence(m_device, m_inFlightFences[i], NULL);
  }

  for (VkSemaphore& sem : m_renderFinishedSems)
    vkDestroySemaphore(m_device, sem, NULL);
}

void Queue::createSyncObjects(u32 numImages) {
  m_renderFinishedSems.resize(numImages);

  VkFenceCreateInfo fenceInfo = {
    .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
    .pNext = nullptr,
    .flags = VK_FENCE_CREATE_SIGNALED_BIT, // Start signaled to avoid stalls
  };

  for (u32 i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    m_imageAvailableSems[i] = wrappers::vk::createSemaphore(m_device);
    VkResult res = vkCreateFence(m_device, &fenceInfo, NULL, &m_inFlightFences[i]);
    CHECK_VK_RESULT(res, "vkCreateFence");
  }

  for (u32 i = 0; i < numImages; i++)
    m_renderFinishedSems[i] = wrappers::vk::createSemaphore(m_device);
}

