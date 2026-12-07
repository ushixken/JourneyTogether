#include "Swapchain.h"
#include <SDL3/SDL.h>
#include <algorithm>
#include <iostream>

Swapchain::Swapchain(Window& window, VulkanContext& vulkan) : m_window{window}, m_vulkan{vulkan} {
}

bool Swapchain::createSwapchain() {
    VkSwapchainCreateInfoKHR swapchainCreateInfo{};
    swapchainCreateInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    swapchainCreateInfo.surface = m_vulkan.getSurface();
    swapchainCreateInfo.imageArrayLayers = 1;
    swapchainCreateInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    swapchainCreateInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    swapchainCreateInfo.queueFamilyIndexCount = 0;
    swapchainCreateInfo.pQueueFamilyIndices = nullptr;
    swapchainCreateInfo.preTransform = m_swapchainSupport.surfaceCapabilities.currentTransform;
    swapchainCreateInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    swapchainCreateInfo.presentMode = VK_PRESENT_MODE_FIFO_KHR;
    swapchainCreateInfo.clipped = VK_TRUE;
    swapchainCreateInfo.oldSwapchain = VK_NULL_HANDLE;

    auto support = m_vulkan.querySwapchainSupport();

    if (!support.has_value()) {
        return false;
    }

    m_swapchainSupport = *support;

    uint32_t imageCount = m_swapchainSupport.surfaceCapabilities.minImageCount + 1;

    if (m_swapchainSupport.surfaceCapabilities.maxImageCount > 0 &&
        imageCount > m_swapchainSupport.surfaceCapabilities.maxImageCount) {
        imageCount = m_swapchainSupport.surfaceCapabilities.maxImageCount;
    }

    swapchainCreateInfo.minImageCount = imageCount;

    bool formatFound{false};

    if (m_swapchainSupport.surfaceFormat.size() == 0) {
        std::cout << "No surface format found\n";
        return false;
    }

    for (uint32_t i{}; i < m_swapchainSupport.surfaceFormat.size(); i++) {
        if (m_swapchainSupport.surfaceFormat[i].format == VK_FORMAT_B8G8R8A8_SRGB &&
            m_swapchainSupport.surfaceFormat[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
            swapchainCreateInfo.imageFormat = VK_FORMAT_B8G8R8A8_SRGB;
            m_imageFormat = VK_FORMAT_B8G8R8A8_SRGB;
            swapchainCreateInfo.imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
            formatFound = true;
            break;
        }
    }

    if (!formatFound) {
        swapchainCreateInfo.imageFormat = m_swapchainSupport.surfaceFormat[0].format;
        m_imageFormat = m_swapchainSupport.surfaceFormat[0].format;
        swapchainCreateInfo.imageColorSpace = m_swapchainSupport.surfaceFormat[0].colorSpace;
    }

    if (m_swapchainSupport.surfaceCapabilities.currentExtent.width != UINT32_MAX) {
        swapchainCreateInfo.imageExtent = m_swapchainSupport.surfaceCapabilities.currentExtent;
    } else {
        int width{};
        int height{};
        bool getWindowSize = SDL_GetWindowSizeInPixels(m_window.getWindow(), &width, &height);

        if (!getWindowSize) {
            return false;
        }

        swapchainCreateInfo.imageExtent.width = static_cast<uint32_t>(width);
        swapchainCreateInfo.imageExtent.height = static_cast<uint32_t>(height);

        if (width <= 0 || height <= 0) {
            return false;
        }

        uint32_t clampedWidth =
            std::clamp(static_cast<uint32_t>(width), m_swapchainSupport.surfaceCapabilities.minImageExtent.width,
                       m_swapchainSupport.surfaceCapabilities.maxImageExtent.width);
        uint32_t clampedHeight =
            std::clamp(static_cast<uint32_t>(height), m_swapchainSupport.surfaceCapabilities.minImageExtent.height,
                       m_swapchainSupport.surfaceCapabilities.maxImageExtent.height);

        swapchainCreateInfo.imageExtent.width = clampedWidth;
        swapchainCreateInfo.imageExtent.height = clampedHeight;
    }

    VkResult createSwapchainResult =
        vkCreateSwapchainKHR(m_vulkan.getDevice(), &swapchainCreateInfo, nullptr, &m_swapchain);

    if (createSwapchainResult != VK_SUCCESS) {
        std::cerr << "Failed to create swapchain: " << createSwapchainResult << '\n';
        return false;
    }

    uint32_t swapchainImageCount{};
    VkResult getSwapchainImagesResult =
        vkGetSwapchainImagesKHR(m_vulkan.getDevice(), m_swapchain, &swapchainImageCount, nullptr);

    if (getSwapchainImagesResult != VK_SUCCESS) {
        std::cerr << "Failed to get swapchain image: " << getSwapchainImagesResult << '\n';
        return false;
    }

    if (swapchainImageCount == 0) {
        std::cerr << "No swapchain images found\n";
        return false;
    }

    m_swapchainImages.resize(swapchainImageCount);

    getSwapchainImagesResult =
        vkGetSwapchainImagesKHR(m_vulkan.getDevice(), m_swapchain, &swapchainImageCount, m_swapchainImages.data());

    if (getSwapchainImagesResult != VK_SUCCESS) {
        std::cerr << "Failed to get swapchain image: " << getSwapchainImagesResult << '\n';
        return false;
    }

    return true;
}

bool Swapchain::createImageViews() {
    m_imageViews.resize(m_swapchainImages.size());
    for (uint32_t i{}; i < m_swapchainImages.size(); i++) {
        VkImageViewCreateInfo imageViewCreateInfo{};
        imageViewCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        imageViewCreateInfo.image = m_swapchainImages[i];
        imageViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        imageViewCreateInfo.format = m_imageFormat;
        imageViewCreateInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        imageViewCreateInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        imageViewCreateInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        imageViewCreateInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
        imageViewCreateInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        imageViewCreateInfo.subresourceRange.baseMipLevel = 0;
        imageViewCreateInfo.subresourceRange.levelCount = 1;
        imageViewCreateInfo.subresourceRange.baseArrayLayer = 0;
        imageViewCreateInfo.subresourceRange.layerCount = 1;

        VkResult createImageViewResult =
            vkCreateImageView(m_vulkan.getDevice(), &imageViewCreateInfo, nullptr, &m_imageViews[i]);

        if (createImageViewResult != VK_SUCCESS) {
            std::cerr << "Failed to create image view: " << createImageViewResult << '\n';
            return false;
        }
    }

    return true;
}

const std::vector<VkImage>& Swapchain::getImages() {
    return m_swapchainImages;
}

Swapchain::~Swapchain() {
    if (!m_imageViews.empty()) {
        for (auto images : m_imageViews) {
            vkDestroyImageView(m_vulkan.getDevice(), images, nullptr);
        }
        m_imageViews.clear();
        std::cout << "Image Views Destroyed\n";
    }

    if (m_swapchain != VK_NULL_HANDLE) {
        vkDestroySwapchainKHR(m_vulkan.getDevice(), m_swapchain, nullptr);
        m_swapchain = VK_NULL_HANDLE;
        std::cout << "Swapchain destroyed\n";
    }
}
