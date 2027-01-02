#include "Renderer.h"
#include <Thalrin/Debug.h>
#include <Thalrin/Engine.h>
#include <Thalrin/Math/Math.h>
#include <Thalrin/Graphics/Mesh.h>
#include <Thalrin/Graphics/MeshGenerator.h>

namespace Thalrin::Graphics
{
	Renderer::Renderer() :
		vulkanDevice(),
		vulkanSurface(),
		swapchain(),
		renderPass(),
		pipeline(),
		commandBuffers(),
		imageAvailableSemaphores(),
		renderFinishedSemaphores(),
		inFlightFences(),
		currentFrame(0),
		angle(0),
		mesh(nullptr)
	{}

	Renderer::~Renderer()
	{}

	void Renderer::Initialize()
	{
		vulkanDevice.CreateInstance();
		vulkanSurface.Create(vulkanDevice.GetInstance(), Engine::GetInstance()->GetWindow().GetInstance(),
			Engine::GetInstance()->GetWindow().GetHWND());
		vulkanDevice.CreatePhysicalDevice(vulkanSurface.GetSurface());
		vulkanDevice.CreateLogicalDevice();
		swapchain.CreateSwapchain(vulkanDevice.GetPhysicalDevice(), vulkanDevice.GetLogicalDevice(),
			vulkanSurface.GetSurface(), Engine::GetInstance()->GetWindow().GetWidth(), Engine::GetInstance()->GetWindow().GetHeight());
		renderPass.Create(vulkanDevice.GetLogicalDevice(), swapchain.GetSwapchainFormat(), swapchain.GetDepthFormat());
		swapchain.CreateDepthBuffer(vulkanDevice.GetPhysicalDevice());
		swapchain.CreateFramebuffers(renderPass.GetRenderPass());
		vulkanDevice.CreateCommandPool();
		CreateCommandBuffers(swapchain.GetImageCount());
		CreateSyncObjects(swapchain.GetImageCount());

		VertexLayout vertexLayout = VertexLayout::Create(VertexLayout::VertexType::PNTC);

		pipeline.Create(vulkanDevice.GetLogicalDevice(), renderPass.GetRenderPass(), swapchain.GetExtent(),
			"Shaders/triangle-shader.vert.spv", "Shaders/triangle-shader.frag.spv",
			vertexLayout, VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST);

		if (mesh == nullptr)
		{
			mesh = MeshGenerator::GenerateCube(1.0f, Colorf(1.0f, 1.0f, 1.0f, 1.0f), true);
		}

		vertexBuffer.Create(vulkanDevice.GetPhysicalDevice(), vulkanDevice.GetLogicalDevice(),
			mesh->vertices.data(), sizeof(PNTCVertex), mesh->vertices.size());

		indexBuffer.Create(vulkanDevice.GetPhysicalDevice(), vulkanDevice.GetLogicalDevice(), mesh->indices);

		delete mesh;
		mesh = nullptr;
	}

	void Renderer::CreateCommandBuffers(uint32_t count)
	{
		commandBuffers.resize(count);

		VkCommandBufferAllocateInfo allocInfo{};
		allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		allocInfo.commandPool = vulkanDevice.GetCommandPool();
		allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		allocInfo.commandBufferCount = count;

		VkResult result = vkAllocateCommandBuffers(vulkanDevice.GetLogicalDevice(), &allocInfo, commandBuffers.data());
		if (result != VK_SUCCESS)
		{
			Debug::LogFatal("Failed to allocate command buffers!");
		}
		Debug::LogInfo("%u command buffers allocated successfully", count);
	}

	void Renderer::CreateSyncObjects(uint32_t frameCount)
	{
		imageAvailableSemaphores.resize(frameCount);
		renderFinishedSemaphores.resize(frameCount);
		inFlightFences.resize(frameCount);

		VkSemaphoreCreateInfo semaphoreInfo{};
		semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

		VkFenceCreateInfo fenceInfo{};
		fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
		fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

		for (uint32_t i = 0; i < frameCount; i++)
		{
			VkResult result = vkCreateSemaphore(vulkanDevice.GetLogicalDevice(), &semaphoreInfo, nullptr, &imageAvailableSemaphores[i]);
			if (result != VK_SUCCESS)
			{
				Debug::LogFatal("Failed to create image available semaphore!");
			}
			Debug::LogInfo("Image available semaphore %d created successfully", i);

			result = vkCreateSemaphore(vulkanDevice.GetLogicalDevice(), &semaphoreInfo, nullptr, &renderFinishedSemaphores[i]);
			if (result != VK_SUCCESS)
			{
				Debug::LogFatal("Failed to create render finished semaphore!");
			}
			Debug::LogInfo("Render finished semaphore %d created successfully", i);

			result = vkCreateFence(vulkanDevice.GetLogicalDevice(), &fenceInfo, nullptr, &inFlightFences[i]);
			if (result != VK_SUCCESS)
			{
				Debug::LogFatal("Failed to create in-flight fence!");
			}
			Debug::LogInfo("In-flight fence %d created successfully", i);
		}
	}

	void Renderer::Render()
	{
		// 1. Wait for previous frame
		vkWaitForFences(vulkanDevice.GetLogicalDevice(), 1, &inFlightFences[currentFrame], VK_TRUE, UINT64_MAX);
		vkResetFences(vulkanDevice.GetLogicalDevice(), 1, &inFlightFences[currentFrame]);

		// 2. Acquire next image
		uint32_t imageIndex;
		vkAcquireNextImageKHR(vulkanDevice.GetLogicalDevice(), swapchain.GetSwapchain(), UINT64_MAX,
			imageAvailableSemaphores[currentFrame], VK_NULL_HANDLE, &imageIndex);

		// 3. Record command buffer
		VkCommandBuffer cmd = commandBuffers[currentFrame];
		vkResetCommandBuffer(cmd, 0);

		VkCommandBufferBeginInfo beginInfo{};
		beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
		vkBeginCommandBuffer(cmd, &beginInfo);

		VkClearValue clearValues[2]{};
		clearValues[0].color = { { 0.0f, 0.0f, 0.0f, 1.0f } };
		clearValues[1].depthStencil = { 1.0f, 0 };

		VkRenderPassBeginInfo renderPassInfo{};
		renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
		renderPassInfo.renderPass = renderPass.GetRenderPass();
		renderPassInfo.framebuffer = swapchain.GetFramebuffers()[imageIndex];
		renderPassInfo.renderArea.offset = { 0, 0 };
		renderPassInfo.renderArea.extent = swapchain.GetExtent();
		renderPassInfo.clearValueCount = 2;
		renderPassInfo.pClearValues = clearValues;

		vkCmdBeginRenderPass(cmd, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);

		//Draw here
		vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline.GetPipeline());

		angle += 90.0f * Engine::GetInstance()->GetTime().GetDeltaTime();
		Matrix4 view = Matrix4::LookAt({ 0, 0, -5 }, { 0, 0, 0 }, { 0, 1, 0 });
		Matrix4 projection = Matrix4::Perspective(
			45.0f,
			(float)swapchain.GetExtent().width / (float)swapchain.GetExtent().height,
			0.1f,
			10.0f);
		Matrix4 model = Matrix4::Rotate(angle, { 0, 1, 0 });
		Matrix4 pushConstants[] = { projection * view * model, model };

		vkCmdPushConstants(cmd, pipeline.GetPipelineLayout(), VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(pushConstants), pushConstants);
		//vkCmdDraw(cmd, 3, 1, 0, 0);

		vertexBuffer.Bind(cmd);
		indexBuffer.Bind(cmd);
		vkCmdDrawIndexed(cmd, indexBuffer.GetIndexCount(), 1, 0, 0, 0);
		//vkCmdDraw(cmd, vertexBuffer.GetVertexCount(), 1, 0, 0);

		vkCmdEndRenderPass(cmd);

		vkEndCommandBuffer(cmd);

		// 4. Submit
		VkSemaphore waitSemaphores[] = { imageAvailableSemaphores[currentFrame] };
		VkPipelineStageFlags waitStages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
		VkSemaphore signalSemaphores[] = { renderFinishedSemaphores[imageIndex] };

		VkSubmitInfo submitInfo{};
		submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
		submitInfo.waitSemaphoreCount = 1;
		submitInfo.pWaitSemaphores = waitSemaphores;
		submitInfo.pWaitDstStageMask = waitStages;
		submitInfo.commandBufferCount = 1;
		submitInfo.pCommandBuffers = &cmd;
		submitInfo.signalSemaphoreCount = 1;
		submitInfo.pSignalSemaphores = signalSemaphores;

		vkQueueSubmit(vulkanDevice.GetGraphicsQueue(), 1, &submitInfo, inFlightFences[currentFrame]);

		VkSwapchainKHR sc = swapchain.GetSwapchain();

		// 5. Present
		VkPresentInfoKHR presentInfo{};
		presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
		presentInfo.waitSemaphoreCount = 1;
		presentInfo.pWaitSemaphores = signalSemaphores;
		presentInfo.swapchainCount = 1;
		presentInfo.pSwapchains = &sc;
		presentInfo.pImageIndices = &imageIndex;

		vkQueuePresentKHR(vulkanDevice.GetGraphicsQueue(), &presentInfo);

		currentFrame = (currentFrame + 1) % commandBuffers.size();
	}
}