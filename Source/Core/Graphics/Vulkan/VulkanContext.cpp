#include "VulkanContext.h"
#include <iostream>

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
    createInfo.enabledExtensionCount = vkWindow.getExtensionCount();
    createInfo.ppEnabledExtensionNames = vkWindow.getExtensionNames();

    VkResult createInstanceResult = vkCreateInstance(&createInfo, nullptr, &instance);
    if (createInstanceResult != VK_SUCCESS) {
        std::cerr << "Failed to create instance: " << createInstanceResult << '\n';
        return false;
    }

    std::cout << "Vulkan instance created successfully\n";

    return true;
}

VulkanContext::~VulkanContext() {
    if (instance != VK_NULL_HANDLE) {
        vkDestroyInstance(instance, nullptr);
        instance = VK_NULL_HANDLE;
    }
    std::cout << "instance destroyed\n";
}
