#include "VulkanContext.h"
#include <iostream>
#include <cstring>

bool VulkanContext::createInstance() {
    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pNext = nullptr;
    appInfo.pApplicationName = "Practice";
    appInfo.pEngineName = "Doom Engine";
    appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.apiVersion = VK_API_VERSION_1_4;

    VkInstanceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pNext = nullptr;
    createInfo.pApplicationInfo = &appInfo;
    createInfo.enabledExtensionCount = m_vkWindow.getExtensionCount();
    createInfo.ppEnabledExtensionNames = m_vkWindow.getExtensionNames();

    VkResult createInstanceResult = vkCreateInstance(&createInfo, nullptr, &m_instance);
    if (createInstanceResult != VK_SUCCESS) {
        std::cerr << "Failed to create instance: " << createInstanceResult << '\n';
        return false;
    }

    std::cout << "Vulkan instance created successfully\n";
    return true;
}

bool VulkanContext::createSurface() {
    bool surface = SDL_Vulkan_CreateSurface(m_vkWindow.getWindow(), m_instance, nullptr, &m_surface);
    if (!surface)
        return false;

    return true;
}

bool VulkanContext::selectPhysicalDevice() {
    uint32_t physicalDeviceCount{};
    VkResult enumPhysicalDevicesResult = vkEnumeratePhysicalDevices(m_instance, &physicalDeviceCount, nullptr);
    if (enumPhysicalDevicesResult != VK_SUCCESS) {
        std::cerr << "Failed to enumerate physical devices: " << enumPhysicalDevicesResult << '\n';
        return false;
    }
    if (physicalDeviceCount == 0) {
        std::cerr << "Theres no physical device found.\n";
        return false;
    }
    m_physicalDevices.resize(physicalDeviceCount);
    enumPhysicalDevicesResult = vkEnumeratePhysicalDevices(m_instance, &physicalDeviceCount, m_physicalDevices.data());
    if (enumPhysicalDevicesResult != VK_SUCCESS) {
        std::cerr << "Failed to enumerate physical devices: " << enumPhysicalDevicesResult << '\n';
        return false;
    }
    while (enumPhysicalDevicesResult == VK_INCOMPLETE) {
        enumPhysicalDevicesResult = vkEnumeratePhysicalDevices(m_instance, &physicalDeviceCount, nullptr);
        if (enumPhysicalDevicesResult != VK_SUCCESS && enumPhysicalDevicesResult != VK_INCOMPLETE) {
            std::cerr << "Failed to enumerate physical devices: " << enumPhysicalDevicesResult << '\n';
            return false;
        }
        if (physicalDeviceCount == 0) {
            std::cerr << "Theres no physical device found.\n";
            return false;
        }
        m_physicalDevices.resize(physicalDeviceCount);
        enumPhysicalDevicesResult =
            vkEnumeratePhysicalDevices(m_instance, &physicalDeviceCount, m_physicalDevices.data());
        if (enumPhysicalDevicesResult != VK_SUCCESS && enumPhysicalDevicesResult != VK_INCOMPLETE) {
            std::cerr << "Failed to enumerate physical devices: " << enumPhysicalDevicesResult << '\n';
            return false;
        }
    }
    m_physicalDevice = m_physicalDevices[0];
    std::cout << "Successfully selected a physical device.\n";
    VkPhysicalDeviceProperties physicalDeviceProperties{};
    vkGetPhysicalDeviceProperties(m_physicalDevice, &physicalDeviceProperties);

    return true;
}

bool VulkanContext::makeDevice() {
    uint32_t queueFamilyPropertyCount{};
    vkGetPhysicalDeviceQueueFamilyProperties(m_physicalDevice, &queueFamilyPropertyCount, nullptr);
    if (queueFamilyPropertyCount == 0) {
        std::cerr << "Theres no Family property found.\n";
        return false;
    }
    std::vector<VkQueueFamilyProperties> queueFamilyProperties(queueFamilyPropertyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(m_physicalDevice, &queueFamilyPropertyCount, queueFamilyProperties.data());
    for (uint32_t i{}; i < queueFamilyPropertyCount; i++) {
        if (queueFamilyProperties[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
            if (m_graphicsIndex == VK_QUEUE_FAMILY_IGNORED) {
                m_graphicsIndex = i;
            }
        }
    }

    if (m_graphicsIndex == VK_QUEUE_FAMILY_IGNORED) {
        std::cerr << "Theres no graphics found\n";
        return false;
    }

    VkDeviceQueueCreateInfo deviceQueueCreateInfo{};
    deviceQueueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    deviceQueueCreateInfo.queueCount = 1;
    deviceQueueCreateInfo.queueFamilyIndex = m_graphicsIndex;
    deviceQueueCreateInfo.pQueuePriorities = &m_queuePriority;

    VkBool32 presentSupport{VK_FALSE};
    VkResult physicalDeviceSurfaceSupportResult =
        vkGetPhysicalDeviceSurfaceSupportKHR(m_physicalDevice, m_graphicsIndex, m_surface, &presentSupport);

    if (physicalDeviceSurfaceSupportResult != VK_SUCCESS) {
        std::cerr << "Theres no physical device surface support: " << physicalDeviceSurfaceSupportResult << '\n';
        return false;
    }

    if (presentSupport == VK_FALSE) {
        std::cout << "Theres no surface support\n";
        return false;
    }

    uint32_t propertyCount{};
    VkResult enumDeviceExtensionResult =
        vkEnumerateDeviceExtensionProperties(m_physicalDevice, nullptr, &propertyCount, nullptr);

    if (enumDeviceExtensionResult != VK_SUCCESS) {
        std::cerr << "Failed to enumerate device extenesion properties: " << enumDeviceExtensionResult << '\n';
        return false;
    }
    std::vector<VkExtensionProperties> extensionProperties{};
    extensionProperties.resize(propertyCount);
    enumDeviceExtensionResult =
        vkEnumerateDeviceExtensionProperties(m_physicalDevice, nullptr, &propertyCount, extensionProperties.data());

    if (enumDeviceExtensionResult != VK_SUCCESS) {
        std::cerr << "Failed to enumerate device extenesion properties: " << enumDeviceExtensionResult << '\n';
        return false;
    }
    const char* const deviceExtension = VK_KHR_SWAPCHAIN_EXTENSION_NAME;
    bool hasExtension{};
    for (uint32_t i{}; i < propertyCount; i++) {
        if (strcmp(extensionProperties[i].extensionName, deviceExtension) == 0) {
            hasExtension = true;
            std::cout << "Device extension is available\n";
        }
    }

    if (!hasExtension) {
        std::cerr << "Theres no extension found\n";
        return false;
    }

    VkPhysicalDeviceDynamicRenderingFeatures physicalDeviceDynamicRenderingFeatures{};
    physicalDeviceDynamicRenderingFeatures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES;

    VkPhysicalDeviceFeatures2 physicalDeviceFeatures{};
    physicalDeviceFeatures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
    physicalDeviceFeatures.pNext = &physicalDeviceDynamicRenderingFeatures;
    vkGetPhysicalDeviceFeatures2(m_physicalDevice, &physicalDeviceFeatures);

    if (!physicalDeviceDynamicRenderingFeatures.dynamicRendering) {
        return false;
    }

    std::cout << "Has Dynamic Rendering\n";

    VkDeviceCreateInfo deviceCreateInfo{};
    deviceCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    deviceCreateInfo.pQueueCreateInfos = &deviceQueueCreateInfo;
    deviceCreateInfo.queueCreateInfoCount = 1;
    deviceCreateInfo.enabledExtensionCount = 1;
    deviceCreateInfo.ppEnabledExtensionNames = &deviceExtension;
    deviceCreateInfo.pNext = &physicalDeviceDynamicRenderingFeatures;

    VkResult createDeviceResult = vkCreateDevice(m_physicalDevice, &deviceCreateInfo, nullptr, &m_device);
    if (createDeviceResult != VK_SUCCESS) {
        std::cerr << "Failed to create device: " << createDeviceResult << '\n';
        return false;
    }

    vkGetDeviceQueue(m_device, m_graphicsIndex, 0, &m_graphicsQueue);

    std::optional<SwapchainSupportDetails> scDetails = querySwapchainSupport();

    if (!scDetails.has_value()) {
        return false;
    }

    if (scDetails->surfaceFormat.empty() || scDetails->presentMode.empty()) {
        return false;
    }

    return true;
}

std::optional<SwapchainSupportDetails> VulkanContext::querySwapchainSupport() {
    SwapchainSupportDetails scDetails;

    VkResult getSurfaceCapabilitiesResult =
        vkGetPhysicalDeviceSurfaceCapabilitiesKHR(m_physicalDevice, m_surface, &scDetails.surfaceCapabilities);
    if (getSurfaceCapabilitiesResult != VK_SUCCESS) {
        std::cerr << "Failed to get surface capabilities: " << getSurfaceCapabilitiesResult << '\n';
        return std::nullopt;
    }

    uint32_t surfaceFormatCount{};
    VkResult getSurfaceFormatsResult =
        vkGetPhysicalDeviceSurfaceFormatsKHR(m_physicalDevice, m_surface, &surfaceFormatCount, nullptr);
    if (getSurfaceFormatsResult != VK_SUCCESS) {
        std::cerr << "Failed to get surface formats: " << getSurfaceFormatsResult << '\n';
        return std::nullopt;
    }
    if (surfaceFormatCount == 0) {
        std::cerr << "No surface format found\n";
        return std::nullopt;
    }

    scDetails.surfaceFormat.resize(surfaceFormatCount);

    getSurfaceFormatsResult = vkGetPhysicalDeviceSurfaceFormatsKHR(m_physicalDevice, m_surface, &surfaceFormatCount,
                                                                   scDetails.surfaceFormat.data());

    if (getSurfaceFormatsResult != VK_SUCCESS) {
        std::cerr << "Failed to get surface formats: " << getSurfaceFormatsResult << '\n';
        return std::nullopt;
    }

    uint32_t presentModeCount{};
    VkResult getSurfacePresentModesResult =
        vkGetPhysicalDeviceSurfacePresentModesKHR(m_physicalDevice, m_surface, &presentModeCount, nullptr);
    if (getSurfacePresentModesResult != VK_SUCCESS) {
        std::cerr << "Failed to get surface present modes: " << getSurfacePresentModesResult << '\n';
        return std::nullopt;
    }
    if (presentModeCount == 0) {
        std::cerr << "Theres no present mode found\n";
        return std::nullopt;
    }

    scDetails.presentMode.resize(presentModeCount);

    getSurfacePresentModesResult = vkGetPhysicalDeviceSurfacePresentModesKHR(
        m_physicalDevice, m_surface, &presentModeCount, scDetails.presentMode.data());

    if (getSurfacePresentModesResult != VK_SUCCESS) {
        std::cerr << "Failed to get surface present modes: " << getSurfacePresentModesResult << '\n';
        return std::nullopt;
    }

    return scDetails;
}
VkSurfaceKHR VulkanContext::getSurface() const {
    return m_surface;
}
VkDevice VulkanContext::getDevice() const {
    return m_device;
}

VulkanContext::~VulkanContext() {
    if (m_device != VK_NULL_HANDLE) {
        vkDestroyDevice(m_device, nullptr);
        m_device = VK_NULL_HANDLE;
        std::cout << "device destroyed\n";
    }
    if (m_surface != VK_NULL_HANDLE) {
        vkDestroySurfaceKHR(m_instance, m_surface, nullptr);
        m_surface = VK_NULL_HANDLE;
        std::cout << "surface destroyed\n";
    }
    if (m_instance != VK_NULL_HANDLE) {
        vkDestroyInstance(m_instance, nullptr);
        m_instance = VK_NULL_HANDLE;
        std::cout << "instance destroyed\n";
    }
}
