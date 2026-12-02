#pragma once

#define VULKAN_HPP_HANDLE_ERROR_OUT_OF_DATE_AS_SUCCESS
#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#define GLFW_INCLUDE_VULKAN

#include "GLFW/glfw3.h"
#include <vulkan/vulkan_raii.hpp>
#include "RenderStructs.h"

// TODO: Allocate larger memory chunks for resources to share using offsets

constexpr uint32_t maxInstances = 500;

struct InstanceData
{
    glm::vec3 position;
    float opacity = 0.f;
};

struct UniformBufferObject
{
    glm::mat4 world;
    glm::mat4 view;
    glm::mat4 proj;
};

class Renderer
{
public:
    Renderer();
    ~Renderer();
    void update(float delta);
    void render();
    void setInstanceData(const std::vector<InstanceData>& data);
    bool isRunning();
    GLFWwindow* getWindow();
private:
    void initWindow();
    void initVulkan();
    void createInstance();
    void createSurface();
    void obtainPhysicalDevice();
    void createLogicalDevice();
    void createSwapChain();
    void createImageViews();
    void createDescriptorSetLayout();
    void createGraphicsPipeline();
    void createCommandPools();
    std::pair<vk::raii::Buffer, vk::raii::DeviceMemory> createBuffer(vk::DeviceSize size, vk::BufferUsageFlags usage, vk::MemoryPropertyFlags properties);
    void copyBuffer(vk::raii::Buffer & srcBuffer, vk::raii::Buffer & dstBuffer, vk::DeviceSize size);
    void createIndexBuffer();
    void createVertexBuffer();
    void createUniformBuffers();
    void createInstanceBuffers();
    void createDescriptorPool();
    void createDescriptorSets();
    uint32_t findMemoryType(uint32_t typeFilter, vk::MemoryPropertyFlags properties);
    void createCommandBuffers();
    void createSyncObjects();
    void cleanupSwapChain();
    void recreateSwapChain();
    void transitionImageLayout(vk::raii::CommandBuffer& commandBuffer, uint32_t imageIndex, vk::ImageLayout oldLayout, vk::ImageLayout newLayout, vk::AccessFlags2 srcAccessMask, vk::AccessFlags2 dstAccessMask, vk::PipelineStageFlags2 srcStageMask, vk::PipelineStageFlags2 dstStageMask);
    vk::raii::ShaderModule createShaderModule(const std::vector<char>& bytecode) const;
    vk::SurfaceFormatKHR chooseSwapSurfaceFormat(const std::vector<vk::SurfaceFormatKHR>&availableFormats);
    vk::PresentModeKHR chooseSwapPresentMode(const std::vector<vk::PresentModeKHR>& availablePresentModes);
    vk::Extent2D chooseSwapExtent(const vk::SurfaceCapabilitiesKHR& capabilities);
    uint32_t chooseSwapMinImageCount(const vk::SurfaceCapabilitiesKHR& capabilities);
    bool isDeviceSuitable(const vk::raii::PhysicalDevice& device); 
    void updateUniformBuffer(uint32_t frame);

    GLFWwindow *window = nullptr;

    vk::raii::Context context;
    vk::raii::Instance instance = nullptr;
    vk::raii::PhysicalDevice physicalDevice = nullptr;
    vk::raii::Device device = nullptr;

    vk::raii::Queue graphicsQueue = nullptr;
    vk::raii::Queue transferQueue = nullptr;

    vk::raii::SurfaceKHR surface = nullptr;
    vk::raii::SwapchainKHR swapChain = nullptr;
    std::vector<vk::Image> swapChainImages;
    vk::SurfaceFormatKHR swapChainSurfaceFormat;
    vk::Extent2D swapChainExtent;
    std::vector<vk::raii::ImageView> swapChainImageViews;

    vk::raii::DescriptorSetLayout descriptorSetLayout = nullptr;
    vk::raii::PipelineLayout pipelineLayout = nullptr;
    vk::raii::Pipeline graphicsPipeline = nullptr;

    vk::raii::Buffer indexBuffer = nullptr;
    vk::raii::DeviceMemory indexBufferMemory = nullptr;
    std::vector<vk::raii::Buffer> uniformBuffers;
    std::vector<vk::raii::DeviceMemory> uniformBuffersMemory;
    std::vector<void*> uniformBuffersMapped;
    vk::raii::DescriptorPool descriptorPool = nullptr;
    std::vector<vk::raii::DescriptorSet> descriptorSets;
    vk::raii::Buffer vertexBuffer = nullptr;
    vk::raii::DeviceMemory vertexBufferMemory = nullptr;

    std::vector<vk::raii::Buffer> instanceBuffers;
    std::vector<vk::raii::DeviceMemory> instanceBuffersMemory;
    std::vector<void*> instanceBuffersMapped;

    vk::raii::CommandPool graphicsCommandPool = nullptr;
    vk::raii::CommandPool transferCommandPool = nullptr;
    std::vector<vk::raii::CommandBuffer> graphicsCommandBuffers;
    std::vector<vk::raii::Semaphore> presentCompleteSemaphores;
    std::vector<vk::raii::Semaphore> renderFinishedSemaphores;
    std::vector<vk::raii::Fence> inFlightFences;
    uint32_t graphicsQueueIndex = ~0;
    uint32_t transferQueueIndex = ~0;
    uint32_t frameIndex = 0;
    uint32_t imageIndex = 0;

    const uint32_t WIDTH = 800;
    const uint32_t HEIGHT = 600;
    const uint32_t MAX_FRAMES_IN_FLIGHT = 2;
    bool running = false;

    const uint32_t VERTEX_BUFFER_SIZE = 1024;
    const std::vector<Vertex> vertices = {
        {{-0.5f, -0.5f, 0.f}, {1.f, 1.f, 1.f}},
        {{0.5f, -0.5f, 0.f}, {1.f, 1.f, 1.f}},
        {{0.5f, 0.5f, 0.f}, {1.f, 1.f, 1.f}},
        {{-0.5f, 0.5f, 0.f}, {1.f, 1.f, 1.f}}
    };
    const std::vector<uint32_t> indices = {
        0, 1, 2, 2, 3, 0
    };

    //MOVEMENT

    glm::vec3 cameraPos = glm::vec3(-8.f, 4.5f, -20.f);
    int numInstances = 0;
};