#pragma once

#include "core/camera.hpp"
#include "renderer/renderer.hpp"

class App {
public:
  App(int width, int height, RendererBackend rendererBackend);
  App(App&&) = delete;
  App(const App&) = delete;
  App& operator=(App&&) = delete;
  App& operator=(const App&) = delete;
  ~App() = default;

  void render();
  void destroy();

private:
  RendererBase* m_renderer;
  Camera m_camera;

private:
  static void windowErrorCallback(int code, const char* desc);
  static void windowKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
  static void windowCursorPosCallback(GLFWwindow* window, double x, double y);
  static void windowFramebufferSizeCallback(GLFWwindow* window, int width, int height);
};

