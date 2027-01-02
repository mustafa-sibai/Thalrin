#pragma once
#include <vulkan/vulkan.h>
#include <string>
#include <vector>
#include <Thalrin/Graphics/API/Vulkan/VertexLayout.h>
#include <Thalrin/API.h>

namespace Thalrin::Graphics::API::Vulkan
{
	class THALRIN_API Pipeline
	{
	private:
		VkDevice device;
		VkPipeline pipeline;
		VkPipelineLayout pipelineLayout;

	public:
		Pipeline();
		~Pipeline();

		void Create(VkDevice device, VkRenderPass renderPass, VkExtent2D extent,
			const std::string& vertexShaderPath, const std::string& fragmentShaderPath,
			const VertexLayout& vertexLayout, VkPrimitiveTopology primitiveTopology);

		VkShaderModule CreateShaderModule(const std::vector<char>& code);

		VkPipeline GetPipeline() const { return pipeline; }
		VkPipelineLayout GetPipelineLayout() const { return pipelineLayout; }
	};
}