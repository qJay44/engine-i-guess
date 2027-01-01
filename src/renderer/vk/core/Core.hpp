#pragma once

#include "../utils_vk.hpp"
#include "Queue.hpp"
#include "device.hpp"
#include "texture.hpp"

class Core {
public:
  Core() = default;
  Core(Core&&) = default;
  Core& operator=(Core&&) = default;

  Core(const Core&) = delete;
  Core& operator=(const Core&) = delete;

  ~Core() = default;

  void init(struct GLFWwindow* window, const char* appName);
  void allocateCommandBuffers(VkCommandBuffer* cmdBufs, u32 count, const char* name = ""); // NOTE: Make sure [cmdBufs] is allocated (CPU side, e.g. malloc, or new)
  void allocateCommandBuffers(std::vector<VkCommandBuffer>& cmdBufs, u32 count, const char* name = "");
  void allocateCommandBuffers(std::vector<VkCommandBuffer>& cmdBufs, const char* name = "");
  void copyBufferToImage(VkBuffer src, VkImage dst, VkExtent3D imgExtent, VkDeviceSize layerSize, u32 layerCount);
  void submitCopyCommand();
  void recreateSwapchain();

  [[nodiscard]] VkDevice getDevice() const;
  [[nodiscard]] u32 getNumImages() const;
  [[nodiscard]] Queue& getQueue();
  [[nodiscard]] BaseImage& getSwapchainColorImage(u32 idx);
  [[nodiscard]] BaseImage& getSwapchainDepthImage(u32 idx);

  template<typename T>
  constexpr void setObjectName(T handle, const char* name) {
    static auto pfnSetName = reinterpret_cast<PFN_vkSetDebugUtilsObjectNameEXT>(
      vkGetInstanceProcAddr(m_instance, "vkSetDebugUtilsObjectNameEXT")
    );

    if (!pfnSetName) return;

    VkDebugUtilsObjectNameInfoEXT nameInfo{};
    nameInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT;
    nameInfo.objectType = utils::vk::VulkanObjectType<T>::value;
    nameInfo.objectHandle = reinterpret_cast<uint64_t>(handle);
    nameInfo.pObjectName = name;

    pfnSetName(m_device, &nameInfo);
  }

  void createTextureFromData(const struct TextureDescriptor& desc);

  void beginDynamicRendering(
    VkCommandBuffer cmdBuf,
    VkImageView colorView,
    VkImageView depthView,
    VkClearValue* clearColor,
    VkClearValue* clearDepth
  );

  void endDynamicRendering(VkCommandBuffer cmdBuf);

  void freeCommandBuffers(VkCommandBuffer* cmdBufs, u32 count);
  void freeCommandBuffers(std::vector<VkCommandBuffer>& cmdBufs);

  void destroy();

private:
    struct {
    u32 packed;
    u8 major;
    u8 minor;
    u8 patch;
  } m_instanceVersion;

  GLFWwindow* m_window;
  VkInstance m_instance;
  VkDebugUtilsMessengerEXT m_debugMessenger;
  VkSurfaceKHR m_surface;
  PhysicalDevices m_physDevices;
  u32 m_queueFamily;
  VkDevice m_device;
  VkSurfaceFormatKHR m_swapchainSurfaceFormat;
  VkSwapchainKHR m_swapchain;
  VkCommandPool m_cmdBufPool;
  Queue m_queue;
  VkCommandBuffer m_copyCmdBuf;

  std::vector<BaseImage> m_swapchainColorImages;
  std::vector<Texture> m_swapchainDepthImages;

private:
  void populateInstanceVersion();

  void createInstance(const char* appName);
  void createDebugMessengerCallback();
  void createSurface(GLFWwindow* window);
  void createPhysicalDevice();
  void createLogicalDevice();
  void createSwapchain(VkExtent2D windowExtent);
  void createCommandBufferPool();
  void createQueue();
  void createDepthResources();

  u32 calcNumMipLevels(VkFormat format, VkExtent3D extent);
  u32 createTextureImageFromData(const TextureDescriptor& desc);

  void createImage(
    VkImageUsageFlags usage,
    VkMemoryPropertyFlagBits propertyFlags,
    u32 mipLevels,
    const TextureDescriptor& desc);

  void updateTextureImage(u32 mipLevels, const TextureDescriptor& desc);

  void generateMipmaps(
    VkImage image,
    VkExtent3D extent,
    VkFormat format,
    u32 layerCount,
    u32 mipLevels
  );

  void transitionImageLayout(
    struct Texture* tex,
    VkFormat format,
    u32 layerCount,
    u32 mipLevels,
    VkImageLayout oldLayout,
    VkImageLayout newLayout
  );

  void destroyDepthResources();
  void destroyQueue();
  void destroyCommandBufferPool();
  void destroySwapchain();
  void destroyLogicalDevice();
  void destroyPhysicalDevice();
  void destroySurface();
  void destroyDebugMessengerCallback();
  void destroyInstance();
};

