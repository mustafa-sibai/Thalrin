#include "VertexLayout.h"
#include <Thalrin/Graphics/Vertex.h>

namespace Thalrin::Graphics::API::Vulkan
{
	VertexLayout::VertexLayout() :
		stride(0),
		attributes()
	{}

	VertexLayout VertexLayout::Create(VertexType type)
	{
		VertexLayout layout;

		switch (type)
		{
		case VertexType::PNTC:
			layout.stride = sizeof(PNTCVertex);

			layout.attributes.resize(4);
			layout.attributes[0].binding = 0;
			layout.attributes[0].location = 0;
			layout.attributes[0].format = VK_FORMAT_R32G32B32_SFLOAT;
			layout.attributes[0].offset = offsetof(PNTCVertex, position);

			layout.attributes[1].binding = 0;
			layout.attributes[1].location = 1;
			layout.attributes[1].format = VK_FORMAT_R32G32B32_SFLOAT;
			layout.attributes[1].offset = offsetof(PNTCVertex, normal);

			layout.attributes[2].binding = 0;
			layout.attributes[2].location = 2;
			layout.attributes[2].format = VK_FORMAT_R32G32_SFLOAT;
			layout.attributes[2].offset = offsetof(PNTCVertex, texCoord);

			layout.attributes[3].binding = 0;
			layout.attributes[3].location = 3;
			layout.attributes[3].format = VK_FORMAT_R32G32B32A32_SFLOAT;
			layout.attributes[3].offset = offsetof(PNTCVertex, color);
			break;

		case VertexType::PNT:
			layout.stride = sizeof(PNTVertex);

			layout.attributes.resize(3);
			layout.attributes[0].binding = 0;
			layout.attributes[0].location = 0;
			layout.attributes[0].format = VK_FORMAT_R32G32B32_SFLOAT;
			layout.attributes[0].offset = offsetof(PNTVertex, position);

			layout.attributes[1].binding = 0;
			layout.attributes[1].location = 1;
			layout.attributes[1].format = VK_FORMAT_R32G32B32_SFLOAT;
			layout.attributes[1].offset = offsetof(PNTVertex, normal);

			layout.attributes[2].binding = 0;
			layout.attributes[2].location = 2;
			layout.attributes[2].format = VK_FORMAT_R32G32_SFLOAT;
			layout.attributes[2].offset = offsetof(PNTVertex, texCoord);
			break;

		case VertexType::PNC:
			layout.stride = sizeof(PNCVertex);

			layout.attributes.resize(3);
			layout.attributes[0].binding = 0;
			layout.attributes[0].location = 0;
			layout.attributes[0].format = VK_FORMAT_R32G32B32_SFLOAT;
			layout.attributes[0].offset = offsetof(PNCVertex, position);

			layout.attributes[1].binding = 0;
			layout.attributes[1].location = 1;
			layout.attributes[1].format = VK_FORMAT_R32G32B32_SFLOAT;
			layout.attributes[1].offset = offsetof(PNCVertex, normal);

			layout.attributes[2].binding = 0;
			layout.attributes[2].location = 2;
			layout.attributes[2].format = VK_FORMAT_R32G32B32A32_SFLOAT;
			layout.attributes[2].offset = offsetof(PNCVertex, color);
			break;

		case VertexType::PT:
			layout.stride = sizeof(PTVertex);

			layout.attributes.resize(2);
			layout.attributes[0].binding = 0;
			layout.attributes[0].location = 0;
			layout.attributes[0].format = VK_FORMAT_R32G32B32_SFLOAT;
			layout.attributes[0].offset = offsetof(PTVertex, position);

			layout.attributes[1].binding = 0;
			layout.attributes[1].location = 1;
			layout.attributes[1].format = VK_FORMAT_R32G32_SFLOAT;
			layout.attributes[1].offset = offsetof(PTVertex, texCoord);
			break;

		case VertexType::PC:
			layout.stride = sizeof(PCVertex);

			layout.attributes.resize(2);
			layout.attributes[0].binding = 0;
			layout.attributes[0].location = 0;
			layout.attributes[0].format = VK_FORMAT_R32G32B32_SFLOAT;
			layout.attributes[0].offset = offsetof(PCVertex, position);

			layout.attributes[1].binding = 0;
			layout.attributes[1].location = 1;
			layout.attributes[1].format = VK_FORMAT_R32G32B32A32_SFLOAT;
			layout.attributes[1].offset = offsetof(PCVertex, color);
			break;

		case VertexType::P:
			layout.stride = sizeof(PVertex);

			layout.attributes.resize(1);
			layout.attributes[0].binding = 0;
			layout.attributes[0].location = 0;
			layout.attributes[0].format = VK_FORMAT_R32G32B32_SFLOAT;
			layout.attributes[0].offset = offsetof(PVertex, position);
			break;
		}

		return layout;
	}
}