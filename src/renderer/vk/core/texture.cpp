#include "texture.hpp"

#include "Core.hpp"
#include <stb/stb_image.h>

void Texture::init(Core* core, const char* name) {
  m_core = core;
  m_name = name;
}

void Texture::loadFromMemory_2D(const void* data, size_t dataSize, VkFormat format) {
  assert(m_core);

  int imgWidth, imgHeight, imgChannels;
  void* pixels = stbi_load_from_memory((const stbi_uc*)data, dataSize, &imgWidth, &imgHeight, &imgChannels, 0);

  // TODO: Should be pass as function argument
  TextureDescriptor desc = {
    .tex = this,
    .imgType = VK_IMAGE_TYPE_2D,
    .imgExtent = {
      .width  = (u32)(imgWidth),
      .height = (u32)(imgHeight),
      .depth  = 1
    },
    .format = format,
    .magFilter = VK_FILTER_LINEAR,
    .minFilter = VK_FILTER_LINEAR,
    .aspectFlags = VK_IMAGE_ASPECT_COLOR_BIT,
    .addressMode = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
    .pixels = pixels,
    .isCubemap = false,
    .genMipmaps = false,
  };

  m_core->createTextureFromData(desc);
}

void Texture::destroy() {
  VkDevice device = m_core->getDevice();

  BaseImage::destroy(device);

  if (m_mem     != VK_NULL_HANDLE) vkFreeMemory(device, m_mem, nullptr);
  if (m_sampler != VK_NULL_HANDLE) vkDestroySampler(device, m_sampler, nullptr);

  m_mem     = VK_NULL_HANDLE;
  m_sampler = VK_NULL_HANDLE;
}

