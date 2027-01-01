#pragma once
#include <vulkan/vulkan.h>
#include <vector>
#include <Thalrin/Platform/Windows/VulkanSurface.h>
#include <Thalrin/Graphics/API/Vulkan/VulkanDevice.h>
#include <Thalrin/Graphics/API/Vulkan/Swapchain.h>
#include <Thalrin/Graphics/API/Vulkan/RenderPass.h>
#include <Thalrin/Graphics/API/Vulkan/Pipeline.h>
#include <Thalrin/Graphics/API/Vulkan/VertexBuffer.h>
#include <Thalrin/Graphics/API/Vulkan/IndexBuffer.h>
#include <Thalrin/Graphics/Mesh.h>
#include <Thalrin/API.h>

namespace Thalrin::Graphics
{
	using namespace Thalrin::Platform::Windows;
	using namespace Thalrin::Graphics::API::Vulkan;

	class THALRIN_API Renderer
	{
	private:
		VulkanDevice vulkanDevice;
		VulkanSurface vulkanSurface;
		Swapchain swapchain;
		RenderPass renderPass;
		Pipeline pipeline;
		VertexBuffer vertexBuffer;
		IndexBuffer indexBuffer;

		std::vector<VkCommandBuffer> commandBuffers;

		std::vector<VkSemaphore> imageAvailableSemaphores;
		std::vector<VkSemaphore> renderFinishedSemaphores;
		std::vector<VkFence> inFlightFences;

		uint32_t currentFrame;

		float angle;

		Mesh* mesh;

	public:
		Renderer();
		~Renderer();

		void CreateCommandBuffers(uint32_t count);
		void CreateSyncObjects(uint32_t frameCount);

		inline void SetMesh(Mesh* mesh) { this->mesh = mesh; }

		void Initialize();
		void Render();
	};
}
