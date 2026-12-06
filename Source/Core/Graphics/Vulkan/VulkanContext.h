#ifndef VULKANCONTEXT_H
#define VULKANCONTEXT_H

#include "vulkan/vulkan.h"
#include "Core/Window/Window.h"

class VulkanContext {
    Window& vkWindow;
    VkInstance instance{VK_NULL_HANDLE};

  public:
    VulkanContext(Window& vkWindow) : vkWindow{vkWindow} {
    }
    bool createInstance();
    ~VulkanContext();
};

#endif
