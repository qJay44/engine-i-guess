#include "app.hpp"

#include <GLFW/glfw3.h>
#include "core/window.hpp"
#include "renderer/renderer_gl_create.hpp"
#include "renderer/renderer_vk_create.hpp"

App::App(int width, int height, RendererBackend rendererBackend) {
  glfwSetErrorCallback(App::windowErrorCallback);

  LOG_INFOf("GLFW config: [%s]", glfwGetVersionString());

  if (getenv("ENABLE_VULKAN_RENDERDOC_CAPTURE") && glfwPlatformSupported(GLFW_PLATFORM_X11)) {
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
    LOG_INFO("RenderDoc detected, using X11 platform");
  }

  glfwInit();

  m_renderer = rendererBackend == RendererBackend_OpenGL
                               ? createRendererGL(width, height)
                               : createRendererVK(width, height);
  m_renderer->init();

  glfwSetWindowUserPointer(m_renderer->m_window, this);
  glfwSetKeyCallback(m_renderer->m_window, windowKeyCallback);
  glfwSetCursorPosCallback(m_renderer->m_window, windowCursorPosCallback);
  glfwSetFramebufferSizeCallback(m_renderer->m_window, windowFramebufferSizeCallback);
  glfwSetInputMode(m_renderer->m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
}

void App::render() {

}

void App::destroy() {
  m_renderer->destroy();
  glfwTerminate();
  LOG_DEBUG("Destroyed app");
}

void App::windowErrorCallback(int code, const char* desc) {
  LOG_ERRORf("GLFW Error (%d): %s", code, desc);
}

void App::windowKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
  // auto* self = (App*)glfwGetWindowUserPointer(window);

  (void)scancode;
  (void)mods;

  switch (key) {
    case GLFW_KEY_ESCAPE:
      glfwSetWindowShouldClose(window, GLFW_TRUE);
      break;
    case GLFW_KEY_1:
      if (action == GLFW_PRESS) {
        // do something
      }
      break;
  }
}

void App::windowCursorPosCallback(GLFWwindow* window, double x, double y) {
  auto* self = (App*)glfwGetWindowUserPointer(window);

  vec2 pos(x, y);
  self->m_camera.moveCallback(pos, windowGetSizef(self->m_renderer->m_window));

  vec2 winCenter = windowGetCenter(window);
  glfwSetCursorPos(window, winCenter.x, winCenter.y);
}

void App::windowFramebufferSizeCallback(GLFWwindow* window, int width, int height) {
  auto* self = (App*)glfwGetWindowUserPointer(window);

  (void)width;
  (void)height;

  self->m_renderer->onResize();
  self->m_camera.setPerspectiveProjection(glm::radians(60.f), windowGetAspectRatio(self->m_renderer->m_window), 0.1f, 100.f);
}

