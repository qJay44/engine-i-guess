#pragma once

enum RendererBackend {
  RendererBackend_OpenGL,
  RendererBackend_Vulkan,
};

struct FrameData {
  float dt;
};

class RendererBase {
public:
  struct GLFWwindow* m_window;

  virtual void init() = 0;
  virtual void onResize() = 0;
  virtual void beginFrame(const FrameData& frameData) = 0;
  virtual void endFrame() = 0;
  virtual void destroy() = 0;
};

