#pragma once

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <vulkan/vk_enum_string_helper.h>

#define CHECK_VK_RESULT(res, msg)                                              \
  if (res != VK_SUCCESS)                                                       \
    LOG_ERRORf(                                                                \
        "[CHECK_VK_RESULT] Code: [%s], Message: \"%s\"",                       \
        string_VkResult(res),                                                  \
        msg);

namespace utils::vk {

static inline bool hasStencilComponent(VkFormat format) {
  return format == VK_FORMAT_D32_SFLOAT_S8_UINT || format == VK_FORMAT_D24_UNORM_S8_UINT;
}

VkFormat findSupportedFormat(
  VkPhysicalDevice physDevice,
  const VkFormat* candidates,
  u32 numCandidates,
  VkImageTiling tiling,
  VkFormatFeatureFlags features
);

u32 getMemoryTypeIndex(
  const VkPhysicalDeviceMemoryProperties& physDeviceMemProps,
  u32 memTypeBitsMask,
  VkMemoryPropertyFlags reqMemPropFlags
);

u32 getBytesPerTexFormat(VkFormat format);

VkExtent2D getWindowExtent(GLFWwindow* window);

template <typename T>
struct VulkanObjectType;

#define DEFINE_VK_OBJECT_TYPE(HandleType, EnumValue)                           \
  template <> struct VulkanObjectType<HandleType> {                            \
    static constexpr VkObjectType value = EnumValue;                           \
  }

DEFINE_VK_OBJECT_TYPE(VkInstance,            VK_OBJECT_TYPE_INSTANCE);
DEFINE_VK_OBJECT_TYPE(VkPhysicalDevice,      VK_OBJECT_TYPE_PHYSICAL_DEVICE);
DEFINE_VK_OBJECT_TYPE(VkDevice,              VK_OBJECT_TYPE_DEVICE);
DEFINE_VK_OBJECT_TYPE(VkQueue,               VK_OBJECT_TYPE_QUEUE);
DEFINE_VK_OBJECT_TYPE(VkSemaphore,           VK_OBJECT_TYPE_SEMAPHORE);
DEFINE_VK_OBJECT_TYPE(VkCommandBuffer,       VK_OBJECT_TYPE_COMMAND_BUFFER);
DEFINE_VK_OBJECT_TYPE(VkFence,               VK_OBJECT_TYPE_FENCE);
DEFINE_VK_OBJECT_TYPE(VkDeviceMemory,        VK_OBJECT_TYPE_DEVICE_MEMORY);
DEFINE_VK_OBJECT_TYPE(VkBuffer,              VK_OBJECT_TYPE_BUFFER);
DEFINE_VK_OBJECT_TYPE(VkImage,               VK_OBJECT_TYPE_IMAGE);
DEFINE_VK_OBJECT_TYPE(VkEvent,               VK_OBJECT_TYPE_EVENT);
DEFINE_VK_OBJECT_TYPE(VkQueryPool,           VK_OBJECT_TYPE_QUERY_POOL);
DEFINE_VK_OBJECT_TYPE(VkBufferView,          VK_OBJECT_TYPE_BUFFER_VIEW);
DEFINE_VK_OBJECT_TYPE(VkImageView,           VK_OBJECT_TYPE_IMAGE_VIEW);
DEFINE_VK_OBJECT_TYPE(VkShaderModule,        VK_OBJECT_TYPE_SHADER_MODULE);
DEFINE_VK_OBJECT_TYPE(VkPipelineLayout,      VK_OBJECT_TYPE_PIPELINE_LAYOUT);
DEFINE_VK_OBJECT_TYPE(VkRenderPass,          VK_OBJECT_TYPE_RENDER_PASS);
DEFINE_VK_OBJECT_TYPE(VkPipeline,            VK_OBJECT_TYPE_PIPELINE);
DEFINE_VK_OBJECT_TYPE(VkDescriptorSetLayout, VK_OBJECT_TYPE_DESCRIPTOR_SET_LAYOUT);
DEFINE_VK_OBJECT_TYPE(VkSampler,             VK_OBJECT_TYPE_SAMPLER);
DEFINE_VK_OBJECT_TYPE(VkDescriptorPool,      VK_OBJECT_TYPE_DESCRIPTOR_POOL);
DEFINE_VK_OBJECT_TYPE(VkDescriptorSet,       VK_OBJECT_TYPE_DESCRIPTOR_SET);
DEFINE_VK_OBJECT_TYPE(VkFramebuffer,         VK_OBJECT_TYPE_FRAMEBUFFER);
DEFINE_VK_OBJECT_TYPE(VkCommandPool,         VK_OBJECT_TYPE_COMMAND_POOL);
DEFINE_VK_OBJECT_TYPE(VkSwapchainKHR,        VK_OBJECT_TYPE_SWAPCHAIN_KHR);

#undef DEFINE_VK_OBJECT_TYPE

} // namespace utils::vk

