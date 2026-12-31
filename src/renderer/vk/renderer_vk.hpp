#pragma once

#include "../renderer.hpp"
#include "core/Core.hpp"

class RendererVK : public RendererBase {
public:
  void init() override;
  void onResize() override;
  void beginFrame(const FrameData& frameData) override;
  void endFrame() override;
  void destroy() override;

private:
  Core m_core;
  VkDevice m_device;
  Queue* m_queue;
  u32 m_numImages;
};

