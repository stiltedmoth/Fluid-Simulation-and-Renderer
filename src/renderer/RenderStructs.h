#pragma once

#include "glm/glm.hpp"
#include <vulkan/vulkan_raii.hpp>

struct Vertex
{
public:
    glm::vec3 position;
    glm::vec3 colour;

    static vk::VertexInputBindingDescription getBindingDescription()
    {
        return {
            .binding = 0,
            .stride = sizeof(Vertex),
            .inputRate = vk::VertexInputRate::eVertex
        };
    }

    static std::array<vk::VertexInputAttributeDescription, 2> getAttributeDescriptions()
    {
        return {{ 
                {
                    .location = 0, .binding = 0, 
                    .format = vk::Format::eR32G32B32Sfloat, 
                    .offset = offsetof(Vertex, position)
                },
                {
                    .location = 1, .binding = 0, 
                    .format = vk::Format::eR32G32B32Sfloat, 
                    .offset = offsetof(Vertex, colour)
                }
        }};
    }
};