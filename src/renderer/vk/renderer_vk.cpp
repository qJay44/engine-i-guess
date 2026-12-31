#include "renderer_vk.hpp"

void RendererVK::init() {
  m_core.init(m_window, "MyProgram");
  m_device = m_core.getDevice();
  m_queue = &m_core.getQueue();
  m_numImages = m_core.getNumImages();
  assert(0 && "Early test exit");
}

void RendererVK::onResize() { assert(0); }
void RendererVK::beginFrame(const FrameData& frameData) { assert(0); }
void RendererVK::endFrame() { assert(0); }
void RendererVK::destroy() { assert(0); }

