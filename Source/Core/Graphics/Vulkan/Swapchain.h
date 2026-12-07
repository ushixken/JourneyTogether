#ifndef SWAPCHAIN_H
#define SWAPCHAIN_H

#include <vulkan/vulkan.h>
#include "VulkanContext.h"
#include "../Source/Core/Window/Window.h"

class Swapchain {
  private:
    Window& m_window;
    VulkanContext& m_vulkan;
    VkSwapchainKHR m_swapchain{VK_NULL_HANDLE};
    SwapchainSupportDetails m_swapchainSupport;
    VkFormat m_imageFormat{};
    std::vector<VkImage> m_swapchainImages{VK_NULL_HANDLE};
    std::vector<VkImageView> m_imageViews{VK_NULL_HANDLE};

  public:
    Swapchain(Window& window, VulkanContext& vulkan);
    bool createSwapchain();
    bool createImageViews();
    const std::vector<VkImage>& getImages();
    ~Swapchain();
};

#endif
