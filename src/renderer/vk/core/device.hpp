#pragma once

#include <vulkan/vulkan_core.h>

struct PhysicalDevice {
public:
  struct {
    u8 variant;
    u8 major;
    u8 minor;
    u8 patch;
  } m_apiVersion;

  VkPhysicalDevice m_physDevice;
  VkPhysicalDeviceProperties m_devProps;
  VkSurfaceCapabilitiesKHR m_surfaceCaps;
  VkPhysicalDeviceMemoryProperties m_memProps;
  VkPhysicalDeviceFeatures m_features;
  VkFormat m_depthFormat;

  std::vector<VkExtensionProperties>   m_extensions;
  std::vector<VkQueueFamilyProperties> m_qFamilyProps;
  std::vector<VkBool32>                m_qSupportsPresent;
  std::vector<VkSurfaceFormatKHR>      m_surfaceFormats;
  std::vector<VkPresentModeKHR>        m_presentModes;

  bool isExtensionSupported(const char* ext) const;
  VkFormatProperties getFormatProperties(VkFormat format) const;

private:
  friend class PhysicalDevices;

  void populatePhysicalDevice(const VkPhysicalDevice vulkanPhysDevice);
  void populateApiVersion();
  void populateExtensions();
  void populateQueueProperties(const VkSurfaceKHR surface);
  void populateSurfaceProperties(const VkSurfaceKHR surface);
  void populatePresentModes(const VkSurfaceKHR surface);
  void populateMemoryProperties();
  void populateFeaturesAndFormat();
};

class PhysicalDevices {
public:
  void enumerate(const VkInstance instance, const VkSurfaceKHR surface);
  u32 selectDevice(VkQueueFlags requiredQueueType, bool supportsPresent);
  const PhysicalDevice& selected() const;

private:
  std::vector<PhysicalDevice> m_devices;
  int m_deviceIdx = -1;
};

