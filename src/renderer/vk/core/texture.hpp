#pragma once

#include "base_image.hpp"

struct Texture : public BaseImage {
  class Core* m_core;

  VkDeviceMemory m_mem;
  VkSampler m_sampler;

  Texture() = default;
  Texture(Texture&&) = default;
  Texture& operator=(Texture&&) = default;
  Texture(const Texture&) = delete;
  Texture& operator=(const Texture&) = delete;

  void init(Core* core, const char* name = "");
  void loadFromMemory_2D(const void* data, size_t dataSize, VkFormat format);

  void imageMemoryBarrier(
    VkCommandBuffer cmd,
    VkImageLayout newLayout,
    VkPipelineStageFlags srcStageMask,
    VkPipelineStageFlags dstStageMask
  );

  void destroy();
};

struct TextureDescriptor {
  Texture* tex;
  VkImageType imgType;
  VkExtent3D imgExtent;
  VkFormat format;
  VkFilter magFilter;
  VkFilter minFilter;
  VkImageAspectFlags aspectFlags;
  VkSamplerAddressMode addressMode;
  const void* pixels;
  bool isCubemap;
  bool genMipmaps;
};

