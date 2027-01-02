#pragma once
#include <vulkan/vulkan.h>
#include <vector>
#include <Thalrin/Graphics/Vertex.h>
#include <Thalrin/API.h>

namespace Thalrin::Graphics::API::Vulkan
{
	class THALRIN_API VertexBuffer
	{
	private:
		VkDevice device;
		VkBuffer buffer;
		VkDeviceMemory memory;
		uint32_t vertexCount;
		void* mappedMemory;

	public:
		VertexBuffer();
		~VertexBuffer();

		void Create(VkPhysicalDevice physicalDevice, VkDevice device, const void* data, uint32_t stride, uint32_t count);
		void Bind(VkCommandBuffer commandBuffer);

		inline VkBuffer GetBuffer() const { return buffer; }
		inline uint32_t GetVertexCount() const { return vertexCount; }
	};
}