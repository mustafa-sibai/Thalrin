#pragma once
#include <vulkan/vulkan.h>
#include <Thalrin/API.h>
#include <Thalrin/Debug.h>

namespace Thalrin::Graphics::API::Vulkan
{
	class THALRIN_API Memory
	{
	public:
		static uint32_t FindMemoryType(VkPhysicalDevice physicalDevice, uint32_t memoryTypeBits, VkMemoryPropertyFlags wanted)
		{
			VkPhysicalDeviceMemoryProperties memoryProperties;
			vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memoryProperties);

			for (uint32_t i = 0; i < memoryProperties.memoryTypeCount; i++)
			{
				bool allowed = memoryTypeBits & (1 << i);
				bool hasProps = (memoryProperties.memoryTypes[i].propertyFlags & wanted) == wanted;

				if (allowed && hasProps)
				{
					return i;
				}
			}

			Debug::LogFatal("Failed to find suitable memory type!");
			return UINT32_MAX;
		}
	};
}