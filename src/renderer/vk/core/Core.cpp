#include "Core.hpp"
// TODO: Queue

#ifdef NDEBUG
constexpr bool ENABLED_VALIADATION_LAYERS = false;
#else
constexpr bool ENABLED_VALIADATION_LAYERS = true;
#endif

#include "texture.hpp"
#include "BufferAndMemory.hpp"
#include "../utils_vk.hpp"
#include "../wrappers_vk.hpp"

namespace {

VKAPI_ATTR VkBool32 VKAPI_CALL DebugMessengerCallback(
  VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
  VkDebugUtilsMessageTypeFlagsEXT messageType,
  const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
  void* pUserData
) {
  (void)pUserData;

  const char* msg = pCallbackData->pMessage;
  std::string finalMessage;
  bool isWordStart = true;

  while (*msg) {
    if (isWordStart) {
      const char* color = nullptr;

      if      (strncmp(msg, "VK_", 3) == 0) color = _LOG_CLR_LIGHT_MAGENTA;
      else if (strncmp(msg, "Vk" , 2) == 0) color = _LOG_CLR_LIGHT_YELLOW;
      else if (strncmp(msg, "vk" , 2) == 0) color = _LOG_CLR_LIGHT_GREEN;

      if (color) {
        const char* end = msg;
        while (*end && (isalnum((byte)*end) || *end == '_' || *end == '(' || *end == ')'))
          end++;

        int len = (int)(end - msg);

        finalMessage += std::format("{}{}" _LOG_CLR_RESET, color, std::string_view(msg).substr(0, len));
        msg = end;
        isWordStart = false;
        continue;
      }
    }

    finalMessage += *msg;
    isWordStart = !(isalnum((byte)*msg) || *msg == '_');
    msg++;
  }

  std::string typeStr = std::format(_LOG_CLR_LIGHT_GRAY "{}" _LOG_CLR_RESET, string_VkDebugUtilsMessageTypeFlagsEXT(messageType));

  switch (messageSeverity) {
    case VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT:
    case VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
      _LOG_PRINTf(_LOG_CLR_WHITE, "VULKAN", "Type: [%s], Message: [%s]\n", typeStr.c_str(), finalMessage.c_str());
      break;
    case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
      _LOG_PRINTf(_LOG_CLR_LIGHT_YELLOW, "VULKAN", "Type: [%s], Message: [%s]\n", typeStr.c_str(), finalMessage.c_str());
      break;
    case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
      _LOG_PRINTf(_LOG_CLR_LIGHT_RED, "VULKAN", "Type: [%s], Message: [%s]\n", typeStr.c_str(), finalMessage.c_str());
      break;
    default:
      LOG_WARNINGf("Unhandled message severity: [%s]", string_VkDebugUtilsMessageSeverityFlagBitsEXT(messageSeverity));
      break;
  }

  return VK_FALSE;
}

u32 ChooseNumImages(const VkSurfaceCapabilitiesKHR& capabilities) {
  u32 requestedNumImages = capabilities.minImageCount + 1;
  u32 finalNumImages = requestedNumImages;

  if (capabilities.maxImageCount > 0 && requestedNumImages > capabilities.maxImageCount)
    finalNumImages = capabilities.maxImageCount;

  return finalNumImages;
}

VkPresentModeKHR ChoosePresentMode(const std::vector<VkPresentModeKHR>& presentModes) {
  for (const VkPresentModeKHR& pm : presentModes)
    if (pm == VK_PRESENT_MODE_IMMEDIATE_KHR)
      return pm;
  return VK_PRESENT_MODE_FIFO_KHR; // Always supported
}

VkExtent2D ChooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities, VkExtent2D windowExtent) {
  if (capabilities.currentExtent.width != UINT32_MAX) {
    return capabilities.currentExtent;
  } else {
    VkExtent2D actualExtent = windowExtent;

    actualExtent.width = std::max(capabilities.minImageExtent.width,
        std::min(capabilities.maxImageExtent.width, actualExtent.width));

    actualExtent.height = std::max(capabilities.minImageExtent.height,
        std::min(capabilities.maxImageExtent.height, actualExtent.height));

    return actualExtent;
  }
}

VkSurfaceFormatKHR ChooseSurfaceFormatAndColorSpace(const std::vector<VkSurfaceFormatKHR>& surfaceFormats) {
  for (const VkSurfaceFormatKHR& sf : surfaceFormats)
    if (sf.format == VK_FORMAT_B8G8R8A8_SRGB && sf.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
      return sf;
  return surfaceFormats[0];
}

} // namespace

void Core::init(GLFWwindow* window, const char* appName) {
  m_window = window;

  createInstance(appName);
  createDebugMessengerCallback();
  createSurface(window);
  createPhysicalDevice();
  createLogicalDevice();
  createSwapchain(utils::vk::getWindowExtent(window));
  createCommandBufferPool();
  createQueue();

  allocateCommandBuffers(&m_copyCmdBuf, 1);

  createDepthResources();
}

void Core::allocateCommandBuffers(VkCommandBuffer* cmdBufs, u32 count, const char* name) {
  assert(cmdBufs);

  VkCommandBufferAllocateInfo cmdBufAllocInfo = {
    .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
    .pNext = nullptr,
    .commandPool = m_cmdBufPool,
    .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
    .commandBufferCount = count,
  };

  VkResult res = vkAllocateCommandBuffers(m_device, &cmdBufAllocInfo, cmdBufs);
  CHECK_VK_RESULT(res, "vkCreateImageView");

  for (u32 i = 0; i < count; i++)
    setObjectName(cmdBufs[i], std::format("%s: %u", name, i).c_str());

  LOG_DEBUGf("Command buffers allocated: [%u]", count);
}

void Core::allocateCommandBuffers(std::vector<VkCommandBuffer>& cmdBufs, u32 count, const char* name) {
  assert(cmdBufs.empty());
  cmdBufs.resize(count);
  allocateCommandBuffers(cmdBufs.data(), cmdBufs.size(), name);
}

void Core::allocateCommandBuffers(std::vector<VkCommandBuffer>& cmdBufs, const char* name) {
  assert(!cmdBufs.empty());
  allocateCommandBuffers(cmdBufs.data(), cmdBufs.size(), name);
}

void Core::copyBufferToImage(
  VkBuffer src,
  VkImage dst,
  VkExtent3D imgExtent,
  VkDeviceSize layerSize,
  u32 layerCount
) {
  wrappers::vk::beginCommandBuffer(m_copyCmdBuf, VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT);

  std::vector<VkBufferImageCopy> bufferImageCopys(layerCount);

  for (u32 i = 0; i < layerCount; i++) {
    bufferImageCopys[i] = (VkBufferImageCopy){
      .bufferOffset = i * layerSize,
      .bufferRowLength = 0,
      .bufferImageHeight = 0,
      .imageSubresource = {
        .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
        .mipLevel = 0,
        .baseArrayLayer = i,
        .layerCount = 1,
      },
      .imageOffset = {},
      .imageExtent = imgExtent,
    };
  }

  vkCmdCopyBufferToImage(m_copyCmdBuf, src, dst, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, layerCount, bufferImageCopys.data());

  wrappers::vk::endCommandBuffer(m_copyCmdBuf);
  submitCopyCommand();
}

void Core::submitCopyCommand() {
  m_queue.submitSync(m_copyCmdBuf);
  m_queue.waitIdle();
}

VkDevice Core::getDevice() const { return m_device; }
Queue &Core::getQueue() { return m_queue; }
u32 Core::getNumImages() const { return m_swapchainImages.size(); }

void Core::createTextureFromData(const TextureDescriptor& desc) {
  u32 mipLevels = createTextureImageFromData(desc);
  if (!desc.genMipmaps)
    mipLevels = 1;

  desc.tex->m_imageView = wrappers::vk::createImageView(m_device, mipLevels, desc);
  desc.tex->m_sampler = wrappers::vk::createTextureSampler(m_device, desc);

  LOG_DEBUG("Created texture from data");
}

void Core::freeCommandBuffers(VkCommandBuffer* cmdBufs, u32 count) {
  assert(cmdBufs);
  m_queue.waitIdle();
  vkFreeCommandBuffers(m_device, m_cmdBufPool, count, cmdBufs);
  LOG_DEBUGf("Command buffers freed: [%u]", count);
}

void Core::freeCommandBuffers(std::vector<VkCommandBuffer>& cmdBufs) {
  assert(!cmdBufs.empty());
  freeCommandBuffers(cmdBufs.data(), cmdBufs.size());
}

void Core::populateInstanceVersion() {
  VkResult res = vkEnumerateInstanceVersion(&m_instanceVersion.packed);
  CHECK_VK_RESULT(res, "vkEnumerateInstanceVersion");

  m_instanceVersion.major = VK_API_VERSION_MAJOR(m_instanceVersion.packed);
  m_instanceVersion.minor = VK_API_VERSION_MINOR(m_instanceVersion.packed);
  m_instanceVersion.patch = VK_API_VERSION_PATCH(m_instanceVersion.packed);

  LOG_DEBUGf("Vulkan loader supports version: %d.%d.%d", m_instanceVersion.major, m_instanceVersion.minor, m_instanceVersion.patch);
}

void Core::createInstance(const char* appName) {
  populateInstanceVersion();

  const char* layers[] = {
    "VK_LAYER_KHRONOS_validation",
  };

  u32 glfwExtensionsCount = 0;
  const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionsCount);

  std::vector<const char*> extensions(glfwExtensions, glfwExtensions + glfwExtensionsCount);

  if constexpr (ENABLED_VALIADATION_LAYERS)
    extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);

  LOG_DEBUG("Using extensions:");
  for (const char* ext : extensions)
    LOG_DEBUGf("\t[%s]", ext);

  VkApplicationInfo appInfo = {
    .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
    .pNext = nullptr,
    .pApplicationName = appName,
    .applicationVersion = VK_MAKE_API_VERSION(0, 1, 0, 0),
    .pEngineName = "Langton's ant 3D",
    .engineVersion = VK_MAKE_API_VERSION(0, 1, 0, 0),
    .apiVersion = VK_MAKE_API_VERSION(0, m_instanceVersion.major, m_instanceVersion.minor, 0),
  };

  VkInstanceCreateInfo createInfo = {
    .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .pApplicationInfo = &appInfo,
    .enabledLayerCount = 0,
    .ppEnabledLayerNames = nullptr,
    .enabledExtensionCount = (u32)extensions.size(),
    .ppEnabledExtensionNames = extensions.data(),
  };

  if constexpr (ENABLED_VALIADATION_LAYERS) {
    createInfo.enabledLayerCount = 1;
    createInfo.ppEnabledLayerNames = layers;
  }

  VkResult res = vkCreateInstance(&createInfo, nullptr, &m_instance);
  CHECK_VK_RESULT(res, "vkCreateInstance");
  LOG_DEBUG("Created instance");
}

void Core::createDebugMessengerCallback() {
  if (!ENABLED_VALIADATION_LAYERS)
    return;

  VkDebugUtilsMessengerCreateInfoEXT createInfo = {
    .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT,
    .pNext = nullptr,
    .flags = 0,
    .messageSeverity =
      // VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
      // VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT |
      VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
      VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT,

    .messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                   VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                   VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT,

    .pfnUserCallback = DebugMessengerCallback,
    .pUserData = nullptr,
  };

  auto func = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(m_instance, "vkCreateDebugUtilsMessengerEXT");
  VkResult res = func ? func(m_instance, &createInfo, nullptr, &m_debugMessenger) : VK_ERROR_EXTENSION_NOT_PRESENT;
  CHECK_VK_RESULT(res, "Failed to set up debug messenger");
  LOG_DEBUG("Created debug utils");
}

void Core::createSurface(GLFWwindow* window) {
  VkResult res = glfwCreateWindowSurface(m_instance, window, nullptr, &m_surface);
  CHECK_VK_RESULT(res, "createSurface] Can't create GLFW window surface");
  LOG_DEBUG("Created GLFW window surface");
}

void Core::createPhysicalDevice() {
  m_physDevices.enumerate(m_instance, m_surface);
  m_queueFamily = m_physDevices.selectDevice(VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT, true);
}

void Core::createLogicalDevice() {
  LOG_DEBUG("Creating logical device");

  float qPriorities[] = {1.f};
  const PhysicalDevice& physDevice = m_physDevices.selected();

  VkDeviceQueueCreateInfo qCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .queueFamilyIndex = m_queueFamily,
    .queueCount = 1,
    .pQueuePriorities = &qPriorities[0],
  };

  std::vector<const char*> deviceExtensions = {
    VK_KHR_SWAPCHAIN_EXTENSION_NAME,
    VK_KHR_SHADER_DRAW_PARAMETERS_EXTENSION_NAME,
  };

  bool deviceSupportsDynamicRendering = physDevice.isExtensionSupported(VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME);
  bool instance_is_1_3_or_more = (m_instanceVersion.major >= 1 && m_instanceVersion.minor >= 3) || m_instanceVersion.major > 1;

  VkPhysicalDeviceVulkan12Features features12{};
  features12.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;

  VkPhysicalDeviceVulkan13Features features13{};
  features13.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;

  VkPhysicalDeviceDynamicRenderingFeaturesKHR dynamicRenderingFeaturesKHR{};
  dynamicRenderingFeaturesKHR.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES_KHR;

  VkPhysicalDeviceSynchronization2FeaturesKHR sync2FeaturesKHR{};
  sync2FeaturesKHR.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES_KHR;

  if (instance_is_1_3_or_more && deviceSupportsDynamicRendering) {
    LOG_DEBUG("The Vulkan instance and device support dynamic rendering as a core feature");

    features13.synchronization2 = VK_TRUE;
    features13.dynamicRendering = VK_TRUE;
    features13.pNext = nullptr;

    features12.pNext = &features13;
    features12.runtimeDescriptorArray = VK_TRUE;
    features12.descriptorIndexing = VK_TRUE;
    features12.shaderSampledImageArrayNonUniformIndexing = VK_TRUE;
    features12.bufferDeviceAddress = VK_TRUE;
    // features12.descriptorBindingPartiallyBound = VK_TRUE;
    // features12.descriptorBindingSampledImageUpdateAfterBind = VK_TRUE;
    // features12.descriptorBindingVariableDescriptorCount = VK_TRUE;
  } else if (m_instanceVersion.minor == 2 && deviceSupportsDynamicRendering) {
    LOG_DEBUG("The Vulkan instance and device support dynamic rendering as an extension feature");

    deviceExtensions.push_back(VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME);
    deviceExtensions.push_back(VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME);

    dynamicRenderingFeaturesKHR.dynamicRendering = VK_TRUE;

    sync2FeaturesKHR.synchronization2 = VK_TRUE;
    sync2FeaturesKHR.pNext = &dynamicRenderingFeaturesKHR;

    features12.pNext = &sync2FeaturesKHR;
    features12.runtimeDescriptorArray = VK_TRUE;
    features12.descriptorIndexing = VK_TRUE;
    features12.shaderSampledImageArrayNonUniformIndexing = VK_TRUE;
    features12.bufferDeviceAddress = VK_TRUE;
    // features12.descriptorBindingPartiallyBound = VK_TRUE;
    // features12.descriptorBindingSampledImageUpdateAfterBind = VK_TRUE;
    // features12.descriptorBindingVariableDescriptorCount = VK_TRUE;
  } else {
    LOG_ERROR("The system doesn't support dynamic rendering");
  }

  if (physDevice.m_features.geometryShader == VK_FALSE)
    LOG_ERROR("The Geometry Shader is not supported");

  if (physDevice.m_features.tessellationShader == VK_FALSE)
    LOG_ERROR("The Tessellation Shader is not supported");

  VkPhysicalDeviceFeatures deviceFeatures{};
  deviceFeatures.geometryShader = VK_TRUE;
  deviceFeatures.tessellationShader = VK_TRUE;
  deviceFeatures.multiDrawIndirect = VK_TRUE;

  VkDeviceCreateInfo deviceCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
    .pNext = &features12,
    .flags = 0,
    .queueCreateInfoCount = 1,
    .pQueueCreateInfos = &qCreateInfo,
    .enabledLayerCount = 0,      // DEPRECATED
    .ppEnabledLayerNames = nullptr, // DEPRECATED
    .enabledExtensionCount = (u32)deviceExtensions.size(),
    .ppEnabledExtensionNames = deviceExtensions.data(),
    .pEnabledFeatures = &deviceFeatures,
  };

  VkResult res = vkCreateDevice(physDevice.m_physDevice, &deviceCreateInfo, nullptr, &m_device);
  CHECK_VK_RESULT(res, "vkCreateDevice");
  LOG_DEBUG("Created logical device");
}

void Core::createSwapchain(VkExtent2D windowExtent) {
  LOG_DEBUG("Creating swapchain");

  const PhysicalDevice& physDevice = m_physDevices.selected();
  u32 numImages = ChooseNumImages(physDevice.m_surfaceCaps);
  VkPresentModeKHR presentMode = ChoosePresentMode(physDevice.m_presentModes);
  VkExtent2D swapchainExtent = ChooseSwapExtent(physDevice.m_surfaceCaps, windowExtent);

  VkImageUsageFlags imageUsage =
    VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
    VK_IMAGE_USAGE_TRANSFER_SRC_BIT |
    VK_IMAGE_USAGE_TRANSFER_DST_BIT;

  m_swapchainSurfaceFormat = ChooseSurfaceFormatAndColorSpace(physDevice.m_surfaceFormats);

  VkSwapchainCreateInfoKHR swapchainCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
    .pNext = nullptr,
    .flags = 0,
    .surface = m_surface,
    .minImageCount = numImages,
    .imageFormat = m_swapchainSurfaceFormat.format,
    .imageColorSpace = m_swapchainSurfaceFormat.colorSpace,
    .imageExtent = swapchainExtent,
    .imageArrayLayers = 1,
    .imageUsage = imageUsage,
    .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
    .queueFamilyIndexCount = 1,
    .pQueueFamilyIndices = &m_queueFamily,
    .preTransform = physDevice.m_surfaceCaps.currentTransform,
    .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
    .presentMode = presentMode,
    .clipped = VK_TRUE,
    .oldSwapchain = VK_NULL_HANDLE,
  };

  VkResult res = vkCreateSwapchainKHR(m_device, &swapchainCreateInfo, NULL, &m_swapchain);
  CHECK_VK_RESULT(res, "vkCreateSwapchainKHR");

  u32 numSwapchainImages;
  res = vkGetSwapchainImagesKHR(m_device, m_swapchain, &numSwapchainImages, NULL);
  CHECK_VK_RESULT(res, "vkGetSwapchainImagesKHR (1)");
  assert(numImages == numSwapchainImages);
  LOG_DEBUGf("Num images: [%u]", numSwapchainImages);

  std::vector<VkImage> images(numSwapchainImages);
  m_swapchainImages.resize(numSwapchainImages);
  res = vkGetSwapchainImagesKHR(m_device, m_swapchain, &numSwapchainImages, images.data());
  CHECK_VK_RESULT(res, "vkGetSwapchainImagesKHR (2)");

  for (u32 i = 0; i < numSwapchainImages; i++) {
    Texture* dummy = (Texture*)&m_swapchainImages[i];
    dummy->m_core = this;

    m_swapchainImages[i] = BaseImage{
      .m_layout = VK_IMAGE_LAYOUT_UNDEFINED,
      .m_format = m_swapchainSurfaceFormat.format,
      .m_isSwapchainImage = true,
      .m_name = std::format("Swapchain image: {}", i).c_str(),
      .m_image = images[i],
    };

    TextureDescriptor desc{};
    desc.tex = dummy;
    desc.format = m_swapchainSurfaceFormat.format;
    desc.aspectFlags = VK_IMAGE_ASPECT_COLOR_BIT;

    m_swapchainImages[i].m_imageView = wrappers::vk::createImageView(m_device, 1, desc),

    setObjectName(m_swapchainImages[i].m_image, m_swapchainImages[i].m_name);
  }

  LOG_DEBUG("Created swapchain");
}

void Core::createCommandBufferPool() {
  VkCommandPoolCreateInfo cmdPoolCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
    .pNext = nullptr,
    .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
    .queueFamilyIndex = m_queueFamily,
  };

  VkResult res = vkCreateCommandPool(m_device, &cmdPoolCreateInfo, NULL, &m_cmdBufPool);
  CHECK_VK_RESULT(res, "vkCreateCommandPool");
  LOG_DEBUG("Created command buffer pool");
}

void Core::createQueue() {
  m_queue.init(m_device, m_swapchain, m_queueFamily, 0, m_swapchainImages.size());
}

void Core::createDepthResources() {
  m_depthImages.resize(m_swapchainImages.size());

  VkExtent2D windowExtent = utils::vk::getWindowExtent(m_window);
  VkExtent3D depthExtent = {
    .width = windowExtent.width,
    .height = windowExtent.height,
    .depth = 1
  };

  const PhysicalDevice& physDevice = m_physDevices.selected();
  VkFormat depthFormat = physDevice.m_depthFormat;
  VkImageUsageFlagBits usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
  VkMemoryPropertyFlagBits propertyFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
  VkImageLayout oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
  VkImageLayout newLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
  u32 mipLevels = 1;

  for (u32 i = 0; i < m_swapchainImages.size(); i++) {
    Texture& tex = m_depthImages[i];
    tex.init(this, std::format("Swapchain [{}] depth image", i).c_str());

    TextureDescriptor desc{};
    desc.tex = &tex,
    desc.imgType = VK_IMAGE_TYPE_2D,
    desc.imgExtent = depthExtent,
    desc.format = depthFormat,
    desc.aspectFlags = VK_IMAGE_ASPECT_DEPTH_BIT,

    createImage(usage, propertyFlags, mipLevels, desc);
    transitionImageLayout(desc.tex, depthFormat, 1, mipLevels, oldLayout, newLayout);
    desc.tex->m_imageView = wrappers::vk::createImageView(m_device, mipLevels, desc);
  }
}

u32 Core::calcNumMipLevels(VkFormat format, VkExtent3D extent) {
  VkFormatProperties formatProps = m_physDevices.selected().getFormatProperties(format);
  u32 mipLevels = 1;

  if (formatProps.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT)
    mipLevels = (u32)(floor(log2(std::max(extent.width, extent.height))) + 1);
  else
    LOG_WARNINGf("Format [%s] doesn't support linear filtering, so no mipmaps will be generated", string_VkFormat(format));

  return mipLevels;
}

u32 Core::createTextureImageFromData(const TextureDescriptor& desc) {
  VkImageUsageFlags usage = (VkImageUsageFlags)(
    VK_IMAGE_USAGE_TRANSFER_SRC_BIT |
    VK_IMAGE_USAGE_TRANSFER_DST_BIT |
    VK_IMAGE_USAGE_SAMPLED_BIT);

  VkMemoryPropertyFlagBits propertyFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
  u32 mipLevels = calcNumMipLevels(desc.format, desc.imgExtent);

  createImage(usage, propertyFlags, mipLevels, desc);
  updateTextureImage(mipLevels, desc);

  return mipLevels;
}

void Core::createImage(
  VkImageUsageFlags usage,
  VkMemoryPropertyFlagBits propertyFlags,
  u32 mipLevels,
  const TextureDescriptor& desc
) {
  VkImageCreateInfo imgInfo = {
    .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
    .pNext = nullptr,
    .flags = desc.isCubemap ? VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT : (VkImageCreateFlagBits)0,
    .imageType = desc.imgType,
    .format = desc.format,
    .extent = desc.imgExtent,
    .mipLevels = mipLevels,
    .arrayLayers = desc.isCubemap ? 6u : 1u,
    .samples = VK_SAMPLE_COUNT_1_BIT,
    .tiling = VK_IMAGE_TILING_OPTIMAL,
    .usage = usage,
    .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
    .queueFamilyIndexCount = 0,
    .pQueueFamilyIndices = nullptr,
    .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
  };

  VkResult res = vkCreateImage(m_device, &imgInfo, NULL, &desc.tex->m_image);
  CHECK_VK_RESULT(res, "vkCreateImage");

  VkMemoryRequirements memReqs{};
  vkGetImageMemoryRequirements(m_device, desc.tex->m_image, &memReqs);

  const PhysicalDevice& physDevice = m_physDevices.selected();
  u32 memTypeIndex = utils::vk::getMemoryTypeIndex(physDevice.m_memProps, memReqs.memoryTypeBits, propertyFlags);

  VkMemoryAllocateInfo memAllocInfo = {
    .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
    .pNext = nullptr,
    .allocationSize = memReqs.size,
    .memoryTypeIndex = memTypeIndex,
  };

  res = vkAllocateMemory(m_device, &memAllocInfo, NULL, &desc.tex->m_mem);
  CHECK_VK_RESULT(res, "vkAllocateMemory");

  // Step 5: bind memory
  res = vkBindImageMemory(m_device, desc.tex->m_image, desc.tex->m_mem, 0);
  CHECK_VK_RESULT(res, "vkBindImageMemory");

  setObjectName(desc.tex->m_image, desc.tex->m_name);
}

void Core::updateTextureImage(u32 mipLevels, const TextureDescriptor& desc) {
  u32 bytesPerPixel = utils::vk::getBytesPerTexFormat(desc.format);
  u32 layerCount = desc.isCubemap ? 6u : 1u;
  VkDeviceSize layerSize = desc.imgExtent.width * desc.imgExtent.height * bytesPerPixel;
  VkDeviceSize imageSize = layerSize * layerCount;

  VkBufferUsageFlags usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
  VkMemoryPropertyFlags properties = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

  const PhysicalDevice& physDevice = m_physDevices.selected();
  BufferAndMemory stagingTex(m_device, physDevice.m_memProps, imageSize, usage, properties);
  stagingTex.update(m_device, desc.pixels, imageSize);

  // 1. Transition the ENTIRE image (all layers, all mip levels) to TRANSFER_DST_OPTIMAL.
  // This prepares Mip 0 to recieve the copy and higher mip to be written to during vkCmdBlitImage.
  transitionImageLayout(desc.tex, desc.format, layerCount, mipLevels, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

  // 2. Copy the stagin buffer into Mip Level 0 ONLY.
  // Inside [copyBufferToImage], ensure the VkBufferImageCopy subresource has mipLevel = 0.
  copyBufferToImage(stagingTex.m_buffer, desc.tex->m_image, desc.imgExtent, layerSize, layerCount);

  // 3. Generate mips. This will sequentially move mips to TRANSFER_SRC_OPTIMAL and finally to SHADER_READ_ONLY_OPTIMAL.
  if (mipLevels > 1)
    generateMipmaps(desc.tex->m_image, desc.imgExtent, desc.format, layerCount, mipLevels);
  else
    transitionImageLayout(desc.tex, desc.format, layerCount, mipLevels, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

  stagingTex.destroy(m_device);
}

void Core::generateMipmaps(
  VkImage image,
  VkExtent3D extent,
  VkFormat format,
  u32 layerCount,
  u32 mipLevels
) {
  wrappers::vk::beginCommandBuffer(m_copyCmdBuf, VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT);

  s32 srcMipWidth = extent.width;
  s32 srcMipHeight = extent.height;
  VkImageLayout oldLayout, newLayout;

  for (u32 i = 1; i < mipLevels; i++) {
    oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    newLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    wrappers::vk::imageMemBarrier(m_copyCmdBuf, image, format, layerCount, 1, i - 1, oldLayout, newLayout);

    s32 dstMipWidth  = srcMipWidth  > 1 ? srcMipWidth  >> 1 : 1;
    s32 dstMipHeight = srcMipHeight > 1 ? srcMipHeight >> 1 : 1;

    VkImageBlit blit = {
      .srcSubresource = {
        .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
        .mipLevel = i - 1,
        .baseArrayLayer = 0,
        .layerCount = 1,
      },
      .srcOffsets = {
        {0, 0, 0},                     // Minimum offset (0, 0, 0)
        {srcMipWidth, srcMipHeight, 1} // Maximum offset
      },
      .dstSubresource = {
        .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
        .mipLevel = i,
        .baseArrayLayer = 0,
        .layerCount = 1,
      },
      .dstOffsets = {
        {0, 0, 0},                     // Minimum offset (0, 0, 0)
        {dstMipWidth, dstMipHeight, 1} // Maximum offset
      },
    };

    vkCmdBlitImage(
      m_copyCmdBuf,
      image,
      VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, // just use [oldLayout] ?
      image,
      VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, // just use [newLayout] ?
      1,
      &blit,
      VK_FILTER_LINEAR
    );

    oldLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    wrappers::vk::imageMemBarrier(m_copyCmdBuf, image, format, layerCount, 1, i - 1, oldLayout, newLayout);

    srcMipWidth = dstMipWidth;
    srcMipHeight = dstMipHeight;
  }
}

void Core::transitionImageLayout(
  struct Texture* tex,
  VkFormat format,
  u32 layerCount,
  u32 mipLevels,
  VkImageLayout oldLayout,
  VkImageLayout newLayout
) {
  wrappers::vk::beginCommandBuffer(m_copyCmdBuf, VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT);
  wrappers::vk::imageMemBarrier(m_copyCmdBuf, tex->m_image, format, layerCount, mipLevels, 0, oldLayout, newLayout);
  wrappers::vk::endCommandBuffer(m_copyCmdBuf);
  submitCopyCommand();
}

