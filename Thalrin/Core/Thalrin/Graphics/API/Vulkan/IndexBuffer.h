#pragma once
#include <vulkan/vulkan.h>
#include <vector>
#include <Thalrin/API.h>

namespace Thalrin::Graphics::API::Vulkan
{
	class THALRIN_API IndexBuffer
	{
	private:
		VkDevice device;
		VkBuffer buffer;
		VkDeviceMemory memory;
		uint32_t indexCount;
		void* mappedMemory;

	public:
		IndexBuffer();
		~IndexBuffer();

		void Create(VkPhysicalDevice physicalDevice, VkDevice device, const std::vector<uint32_t>& indecies);
		void Bind(VkCommandBuffer commandBuffer);

		inline VkBuffer GetBuffer() const { return buffer; }
		inline uint32_t GetIndexCount() const { return indexCount; }
	};
}