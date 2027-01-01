#include "renderer_vk.hpp"

#include "wrappers_vk.hpp"

void RendererVK::init() {
  m_core.init(m_window, "MyProgram");
  m_device = m_core.getDevice();
  m_queue = &m_core.getQueue();
  m_numImages = m_core.getNumImages();
  m_core.allocateCommandBuffers(m_cmdBufsScene, m_numImages, "Scene");

  recordSceneCommandBuffers();
}

void RendererVK::onResize() {
  m_framebufferResized = true;
  LOG_DEBUG("Vulkan resize callback");
}

void RendererVK::beginFrame(const FrameData& frameData) {
  // ----- Resize check ------------------------------------------------------------------------------------------------------------ //

  u32 imageIndex;
  VkResult acquireResult = m_queue->acquireNextImage(&imageIndex);

  if (m_framebufferResized ||
    acquireResult == VK_ERROR_OUT_OF_DATE_KHR ||
    acquireResult == VK_SUBOPTIMAL_KHR
  ) {
    m_core.recreateSwapchain();
    m_framebufferResized = false;
    m_queue = &m_core.getQueue();
    recordSceneCommandBuffers();

    return;
  }

  // ----- Updates ----------------------------------------------------------------------------------------------------------------- //

  // Nothing to record for now

  // ----- Present (Draw) ---------------------------------------------------------------------------------------------------------- //

  u32 numCmdBufs = 1;
  std::vector<VkCommandBuffer> cmdBufs;
  cmdBufs.reserve(numCmdBufs);

  cmdBufs.push_back(m_cmdBufsScene[imageIndex]);

  m_queue->submitAsync(cmdBufs, imageIndex);
  VkResult presentResult = m_queue->present(imageIndex);

  if (presentResult == VK_ERROR_OUT_OF_DATE_KHR || presentResult == VK_SUBOPTIMAL_KHR)
    m_framebufferResized = true;

  // --------------------------------------------------------------------------------------------------------------------------------- //
}

void RendererVK::endFrame() {
  // Nothing to do here for now
}

void RendererVK::destroy() {
  LOG_DEBUG("---------------------------------------- Destroying Vulkan renderer ----------------------------------------");

  vkDeviceWaitIdle(m_device);

  // ----- Renderer resources ------------------------------------------------------------------------------------------------------ //

  m_core.freeCommandBuffers(m_cmdBufsScene);

  // ----- Core resoureces --------------------------------------------------------------------------------------------------------- //

  m_core.destroy();

  // --------------------------------------------------------------------------------------------------------------------------------- //

  LOG_DEBUG("Destroyed Vulkan renderer");
}

void RendererVK::beginRendering(
  VkCommandBuffer cmdBuf,
  VkImageView colorView,
  VkImageView depthView,
  bool isFirstCommandBuffer
) {
  if (isFirstCommandBuffer) {
    VkClearValue clearColor = {
      .color = {{0, 0, 0, 1}},
    };

    VkClearValue clearDepth = {
      .depthStencil = {
        .depth = 1.f,
        .stencil = 0,
      },
    };

    m_core.beginDynamicRendering(cmdBuf, colorView, depthView, &clearColor, &clearDepth);
  } else {
    m_core.beginDynamicRendering(cmdBuf, colorView, depthView, nullptr, nullptr);
  }
}

void RendererVK::endRendering(VkCommandBuffer cmdBuf) {
  m_core.endDynamicRendering(cmdBuf);
}

void RendererVK::recordSceneCommandBuffers() {
  bool isFirstCommandBuffer = true;

  for (u32 i = 0; i < m_numImages; i++) {
    BaseImage& swapchainColorImage = m_core.getSwapchainColorImage(i);
    BaseImage& swapchainDepthImage = m_core.getSwapchainDepthImage(i);
    VkCommandBuffer cmdBuf = m_cmdBufsScene[i];

    wrappers::vk::beginCommandBuffer(cmdBuf, VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT);

    swapchainColorImage.transitionLayout(cmdBuf, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    beginRendering(cmdBuf, swapchainColorImage.m_imageView, swapchainDepthImage.m_imageView, isFirstCommandBuffer);
    // Draw here
    endRendering(cmdBuf);

    swapchainColorImage.transitionLayout(cmdBuf, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);

    wrappers::vk::endCommandBuffer(cmdBuf);
  }
}

