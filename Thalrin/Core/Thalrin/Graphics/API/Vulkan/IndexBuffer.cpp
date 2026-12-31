#include "IndexBuffer.h"
#include <Thalrin/Debug.h>
#include <Thalrin/Graphics/API/Vulkan/Memory.h>

namespace Thalrin::Graphics::API::Vulkan
{
	IndexBuffer::IndexBuffer() :
		device(nullptr), buffer(nullptr), memory(nullptr), indexCount(0),
		mappedMemory(nullptr)
	{}

	IndexBuffer::~IndexBuffer()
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

	void IndexBuffer::Create(VkPhysicalDevice physicalDevice, VkDevice device, const std::vector<uint32_t>& indices)
	{
		this->device = device;
		indexCount = static_cast<uint32_t>(indices.size());

		VkBufferCreateInfo indexBufferCreateInfo{};
		indexBufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
		indexBufferCreateInfo.usage = VK_BUFFER_USAGE_INDEX_BUFFER_BIT;
		indexBufferCreateInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
		indexBufferCreateInfo.size = sizeof(uint32_t) * indices.size();

		VkResult result = vkCreateBuffer(device, &indexBufferCreateInfo, nullptr, &buffer);
		if (result != VK_SUCCESS)
		{
			Debug::LogFatal("Failed to create Vulkan index buffer!");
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
			Debug::LogFatal("Failed to allocate Vulkan index buffer memory!");
		}

		vkBindBufferMemory(device, buffer, memory, 0);

		result = vkMapMemory(device, memory, 0, indexBufferCreateInfo.size, 0, &mappedMemory);
		if (result != VK_SUCCESS)
		{
			Debug::LogFatal("Failed to map Vulkan index buffer memory!");
		}

		memcpy(mappedMemory, indices.data(), indexBufferCreateInfo.size);

		vkUnmapMemory(device, memory);
	}

	void IndexBuffer::Bind(VkCommandBuffer commandBuffer)
	{
		VkDeviceSize offset = 0;
		vkCmdBindIndexBuffer(commandBuffer, buffer, offset, VK_INDEX_TYPE_UINT32);
	}
}