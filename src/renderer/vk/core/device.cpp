#pragma once

#include "device.hpp"
#include "../utils_vk.hpp"

// ----- struct PhysicalDevice --------------------------------------------------------------------------------------------------- //

bool PhysicalDevice::isExtensionSupported(const char* ext) const {
  bool ret = false;

  for (const auto& e : m_extensions) {
    if (!strcmp(ext, e.extensionName)) {
      ret = true;
      break;
    }
  }

  LOG_DEBUGf("Device extension [%s] [%s] supported", ext, ret ? "is" : "is not");

  return ret;
}

VkFormatProperties PhysicalDevice::getFormatProperties(VkFormat format) const {
  VkFormatProperties props;
  vkGetPhysicalDeviceFormatProperties(m_physDevice, format, &props);
  return props;
}

void PhysicalDevice::populatePhysicalDevice(const VkPhysicalDevice vulkanPhysDevice) {
  m_physDevice = vulkanPhysDevice;
  vkGetPhysicalDeviceProperties(vulkanPhysDevice, &m_devProps);
  LOG_DEBUGf("Device name: [%s]", m_devProps.deviceName);
}

void PhysicalDevice::populateApiVersion() {
  u32 apiVer = m_devProps.apiVersion;

  m_apiVersion.variant = VK_API_VERSION_MAJOR(apiVer);
  m_apiVersion.major   = VK_API_VERSION_MAJOR(apiVer);
  m_apiVersion.minor   = VK_API_VERSION_MINOR(apiVer);
  m_apiVersion.patch   = VK_API_VERSION_PATCH(apiVer);

  LOG_DEBUGf("\tAPI version: %d.%d.%d.%d",
    m_apiVersion.variant,
    m_apiVersion.major,
    m_apiVersion.minor,
    m_apiVersion.patch
  );
}

void PhysicalDevice::populateExtensions() {
  u32 numExtensions;
  VkResult res = vkEnumerateDeviceExtensionProperties(m_physDevice, nullptr, &numExtensions, nullptr);
  CHECK_VK_RESULT(res, "vkEnumerateDeviceExtensionProperties (1)");

  m_extensions.resize(numExtensions);
  res = vkEnumerateDeviceExtensionProperties(m_physDevice, nullptr, &numExtensions, m_extensions.data());
  CHECK_VK_RESULT(res, "vkEnumerateDeviceExtensionProperties (2)");

  LOG_DEBUG_VERBOSE("Supported extensions:");
  for (size_t i = 0; i < numExtensions; i++)
    LOG_DEBUGf_VERBOSE("\t%s", m_extensions[i].extensionName);
}

void PhysicalDevice::populateQueueProperties(const VkSurfaceKHR surface) {
  u32 numQFamilies;
  vkGetPhysicalDeviceQueueFamilyProperties(m_physDevice, &numQFamilies, nullptr);
  LOG_DEBUGf("Num of family queues: [%u]", numQFamilies);
  m_qFamilyProps.resize(numQFamilies);
  m_qSupportsPresent.resize(numQFamilies);
  vkGetPhysicalDeviceQueueFamilyProperties(m_physDevice, &numQFamilies, m_qFamilyProps.data());

  for (u32 q = 0; q < numQFamilies; q++) {
    const VkQueueFamilyProperties QFamilyProp = m_qFamilyProps[q];

    LOG_DEBUGf("\tFamily: [%u], Num queues: [%u]", q, QFamilyProp.queueCount);
    VkQueueFlags flags = QFamilyProp.queueFlags;
    LOG_DEBUGf("\tGFX: [%s], Compute: [%s], Transfer: [%s], Sparse binding: [%s]",
      flags & VK_QUEUE_GRAPHICS_BIT       ? "Yes" : "No",
      flags & VK_QUEUE_COMPUTE_BIT        ? "Yes" : "No",
      flags & VK_QUEUE_TRANSFER_BIT       ? "Yes" : "No",
      flags & VK_QUEUE_SPARSE_BINDING_BIT ? "Yes" : "No"
    );

    VkResult res = vkGetPhysicalDeviceSurfaceSupportKHR(m_physDevice, q, surface, &m_qSupportsPresent[q]);
    CHECK_VK_RESULT(res, "vkGetPhysicalDeviceSurfaceSupportKHR");
  }
}

void PhysicalDevice::populateSurfaceProperties(const VkSurfaceKHR surface) {
  u32 numSurfaceFormats;
  VkResult res = vkGetPhysicalDeviceSurfaceFormatsKHR(m_physDevice, surface, &numSurfaceFormats, nullptr);
  CHECK_VK_RESULT(res, "vkGetPhysicalDeviceSurfaceFormatsKHR (1)");
  assert(numSurfaceFormats);

  m_surfaceFormats.resize(numSurfaceFormats);
  res = vkGetPhysicalDeviceSurfaceFormatsKHR(m_physDevice, surface, &numSurfaceFormats, m_surfaceFormats.data());
  CHECK_VK_RESULT(res, "vkGetPhysicalDeviceSurfaceFormatsKHR (2)");

  for (u32 sf = 0; sf < numSurfaceFormats; sf++) {
    const VkSurfaceFormatKHR surfaceFormat = m_surfaceFormats[sf];
    LOG_DEBUGf_VERBOSE("\tFormat: [%s], color space: [%s]",
      string_VkFormat(surfaceFormat.format),
      string_VkColorSpaceKHR(surfaceFormat.colorSpace));
  }

  res = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(m_physDevice, surface, &m_surfaceCaps);
  CHECK_VK_RESULT(res, "vkGetPhysicalDeviceSurfaceCapabilitiesKHR");

  const VkImageUsageFlags& flags = m_surfaceCaps.supportedUsageFlags;

  if (flags & VK_IMAGE_USAGE_TRANSFER_SRC_BIT)             LOG_DEBUG("Image usage transfer src is supported");
  if (flags & VK_IMAGE_USAGE_TRANSFER_DST_BIT)             LOG_DEBUG("Image usage transfer dest is supported");
  if (flags & VK_IMAGE_USAGE_SAMPLED_BIT)                  LOG_DEBUG("Image usage sampled is supported");
  if (flags & VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT)         LOG_DEBUG("Image usage color attachment is supported");
  if (flags & VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT) LOG_DEBUG("Image usage depth stencil attachment is supported");
  if (flags & VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT)     LOG_DEBUG("Image usage transient attachment is supported");
  if (flags & VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT)         LOG_DEBUG("Image usage input attachment is supported");
}

void PhysicalDevice::populatePresentModes(const VkSurfaceKHR surface) {
  u32 numPresentModes;
  VkResult res = vkGetPhysicalDeviceSurfacePresentModesKHR(m_physDevice, surface, &numPresentModes, nullptr);
  CHECK_VK_RESULT(res, "vkGetPhysicalDeviceSurfacePresentModesKHR (1)");
  assert(numPresentModes);

  LOG_DEBUGf("Num presentation modes: [%u]", numPresentModes);
  m_presentModes.resize(numPresentModes);

  res = vkGetPhysicalDeviceSurfacePresentModesKHR(m_physDevice, surface, &numPresentModes, m_presentModes.data());
  CHECK_VK_RESULT(res, "vkGetPhysicalDeviceSurfacePresentModesKHR (2)");
}

void PhysicalDevice::populateMemoryProperties() {
  vkGetPhysicalDeviceMemoryProperties(m_physDevice, &m_memProps);

  LOG_DEBUGf("Num memory types: [%u]", m_memProps.memoryTypeCount);

  for (u32 mt = 0; mt < m_memProps.memoryTypeCount; mt++) {
    LOG_DEBUGf("Memory type [%u]: flags [%s] heap [%u]",
      mt,
      string_VkMemoryPropertyFlags(m_memProps.memoryTypes[mt].propertyFlags).c_str(),
      m_memProps.memoryTypes[mt].heapIndex
    );
  }

  LOG_DEBUGf("Num heap types: [%u]", m_memProps.memoryHeapCount);
}

void PhysicalDevice::populateFeaturesAndFormat() {
  vkGetPhysicalDeviceFeatures(m_physDevice, &m_features);

  u32 numCandidates = 3;
  VkFormat candidates[] = {
    VK_FORMAT_D32_SFLOAT,
    VK_FORMAT_D32_SFLOAT_S8_UINT,
    VK_FORMAT_D24_UNORM_S8_UINT,
  };

  m_depthFormat = utils::vk::findSupportedFormat(
    m_physDevice,
    candidates,
    numCandidates,
    VK_IMAGE_TILING_OPTIMAL,
    VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT
  );
}

// ----- struct PhysicalDevices -------------------------------------------------------------------------------------------------- //

void PhysicalDevices::enumerate(const VkInstance instance, const VkSurfaceKHR surface) {
  u32 numDevices;
  VkResult res = vkEnumeratePhysicalDevices(instance, &numDevices, nullptr);
  CHECK_VK_RESULT(res, "vkEnumeratePhysicalDevices (1)");
  LOG_DEBUGf("Num physical devices: [%d]", numDevices);

  m_devices.resize(numDevices);
  std::vector<VkPhysicalDevice> devicesHandles(numDevices);

  res = vkEnumeratePhysicalDevices(instance, &numDevices, devicesHandles.data());
  CHECK_VK_RESULT(res, "vkEnumeratePhysicalDevices (2)");

  for (u32 i = 0; i < numDevices; i++) {
    PhysicalDevice& myPhysDevice = m_devices[i];

    myPhysDevice.populatePhysicalDevice(devicesHandles[i]);
    myPhysDevice.populateApiVersion();
    myPhysDevice.populateExtensions();
    myPhysDevice.populateQueueProperties(surface);
    myPhysDevice.populateSurfaceProperties(surface);
    myPhysDevice.populatePresentModes(surface);
    myPhysDevice.populateMemoryProperties();
    myPhysDevice.populateFeaturesAndFormat();
  }
}

u32 PhysicalDevices::selectDevice(VkQueueFlags requiredQueueType, bool supportsPresent) {
  for (u32 i = 0; i < m_devices.size(); i++) {
    const PhysicalDevice& myPhysDevice = m_devices[i];

    for (u32 j = 0; j < myPhysDevice.m_qFamilyProps.size(); j++) {
      if ((myPhysDevice.m_qFamilyProps[j].queueFlags & requiredQueueType) && myPhysDevice.m_qSupportsPresent[j] == supportsPresent) {
        m_deviceIdx = (int)i;
        LOG_DEBUGf("Using GFX device [%d] and queue family [%u]", m_deviceIdx, j);
        return j;
      }
    }
  }

  LOG_ERRORf("Required queue type [%u] and supports present [%u] not found", requiredQueueType, supportsPresent);
}

const PhysicalDevice& PhysicalDevices::selected() const {
  if (m_deviceIdx == -1)
    LOG_ERROR("A physical device has not been selected");

  return m_devices[m_deviceIdx];
}

// --------------------------------------------------------------------------------------------------------------------------------- //

