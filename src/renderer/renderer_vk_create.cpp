#include "renderer_vk_create.hpp"

#include "vk/renderer_vk.hpp"

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

RendererBase* createRendererVK(int width, int height) {
  if (!glfwVulkanSupported())
    LOG_ERROR("Current GLFW doesn't support Vulkan");

  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

  GLFWwindow* window = glfwCreateWindow(width, height, "MyProgram", nullptr, nullptr);
  if (!window)
    LOG_ERROR("Failed to create window with Vulkan context");

  RendererVK* renderer = new RendererVK();
  renderer->m_window = window;

  LOG_DEBUGf("Created GLFW [%dx%d] window with Vulkan context", width, height);

  return renderer;
}

