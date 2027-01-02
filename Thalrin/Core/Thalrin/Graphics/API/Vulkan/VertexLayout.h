#pragma once
#include <vulkan/vulkan.h>
#include <vector>

namespace Thalrin::Graphics::API::Vulkan
{
	class VertexLayout
	{
	private:
		uint32_t stride;
		std::vector<VkVertexInputAttributeDescription> attributes;

	public:
		enum class VertexType
		{
			PNTC,
			PNT,
			PNC,
			PT,
			PC,
			P
		};

	private:
		VertexLayout();

	public:
		static VertexLayout Create(VertexType type);

		inline uint32_t GetStride() const { return stride; }
		inline const std::vector<VkVertexInputAttributeDescription>& GetAttributes() const { return attributes; }
	};
}