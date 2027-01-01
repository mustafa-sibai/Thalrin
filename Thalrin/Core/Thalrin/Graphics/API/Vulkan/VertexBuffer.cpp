#include "VertexBuffer.h"
#include <Thalrin/Debug.h>
#include <Thalrin/Graphics/API/Vulkan/Memory.h>

namespace Thalrin::Graphics::API::Vulkan
{
	VertexBuffer::VertexBuffer() :
		device(nullptr), buffer(nullptr), memory(nullptr), vertexCount(0),
		mappedMemory(nullptr)
	{}

	VertexBuffer::~VertexBuffer()
	{
		if (buffer != nullptr)
		{
			//vkDestroyBuffer(device, buffer, nullptr);
		}
		if (memory != nullptr)
		{
			//vkFreeMemory(device, memory, nullptr);
		}
	}

	void VertexBuffer::Create(VkPhysicalDevice physicalDevice, VkDevice device, const std::vector<PNTCVertex>& vertices)
	{
		this->device = device;
		vertexCount = static_cast<uint32_t>(vertices.size());

		VkBufferCreateInfo vertexBufferCreateInfo{};
		vertexBufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
		vertexBufferCreateInfo.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
		vertexBufferCreateInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
		vertexBufferCreateInfo.size = sizeof(PNTCVertex) * vertices.size();

		VkResult result = vkCreateBuffer(device, &vertexBufferCreateInfo, nullptr, &buffer);
		if (result != VK_SUCCESS)
		{
			Debug::LogFatal("Failed to create Vulkan vertex buffer!");
		}

		VkMemoryRequirements memoryRequirements;
		vkGetBufferMemoryRequirements(device, buffer, &memoryRequirements);

		uint32_t typeIndex = Memory::FindMemoryType(physicalDevice, memoryRequirements.memoryTypeBits,
			VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

		VkMemoryAllocateInfo memoryAllocateInfo{};
		memoryAllocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
		memoryAllocateInfo.allocationSize = memoryRequirements.size;
		memoryAllocateInfo.memoryTypeIndex = typeIndex;

		result = vkAllocateMemory(device, &memoryAllocateInfo, nullptr, &memory);
		if (result != VK_SUCCESS)
		{
			Debug::LogFatal("Failed to allocate Vulkan vertex buffer memory!");
		}

		vkBindBufferMemory(device, buffer, memory, 0);

		result = vkMapMemory(device, memory, 0, vertexBufferCreateInfo.size, 0, &mappedMemory);
		if (result != VK_SUCCESS)
		{
			Debug::LogFatal("Failed to map Vulkan vertex buffer memory!");
		}

		memcpy(mappedMemory, vertices.data(), vertexBufferCreateInfo.size);

		vkUnmapMemory(device, memory);
	}

	void VertexBuffer::Bind(VkCommandBuffer commandBuffer)
	{
		VkDeviceSize offset = 0;
		vkCmdBindVertexBuffers(commandBuffer, 0, 1, &buffer, &offset);
	}
}