#ifndef VULKANCONTEXT_H
#define VULKANCONTEXT_H

#include <vulkan/vulkan.h>
#include "Core/Window/Window.h"
#include <vector>
#include <optional>

struct SwapchainSupportDetails {
    VkSurfaceCapabilitiesKHR surfaceCapabilities{};
    std::vector<VkPresentModeKHR> presentMode{};
    std::vector<VkSurfaceFormatKHR> surfaceFormat{};
};

class VulkanContext {
    Window& m_vkWindow;
    uint32_t propertyCount{};
    VkInstance m_instance{VK_NULL_HANDLE};
    VkSurfaceKHR m_surface{VK_NULL_HANDLE};
    std::vector<VkPhysicalDevice> m_physicalDevices{};
    VkPhysicalDevice m_physicalDevice{VK_NULL_HANDLE};
    VkDevice m_device{VK_NULL_HANDLE};
    uint32_t m_graphicsIndex{VK_QUEUE_FAMILY_IGNORED};
    float m_queuePriority = 1.0f;
    VkQueue m_graphicsQueue{VK_NULL_HANDLE};

  public:
    VulkanContext(Window& vkWindow) : m_vkWindow{vkWindow} {
    }
    bool createInstance();
    bool createSurface();
    bool selectPhysicalDevice();
    bool makeDevice();
    std::optional<SwapchainSupportDetails> querySwapchainSupport();
    VkSurfaceKHR getSurface() const;
    VkDevice getDevice() const;
    ~VulkanContext();
};

#endif
