#include <cstdint>
#include <format>
#include <memory>
#include <optional>

#include "ScriptableEntity.h"

#include "Core/Log.h"
#include "ECS/Components.h"
#include "ECS/Entity.h"
#include "Render/IRenderer.h"

namespace Sauce
{
	std::shared_ptr<Entity> ScriptableEntity::CreateEntity()
	{
		return m_Entity.m_Scene->CreateEntity();
	}

	std::shared_ptr<Entity> ScriptableEntity::CreateEntity(const std::string &name)
	{
		return m_Entity.m_Scene->CreateEntity(name);
	}

	std::optional<std::shared_ptr<Entity>> ScriptableEntity::GetEntity(const std::string &name)
	{
	    auto view = m_Entity.m_Scene->m_Registry.view<const UUIDComponent>();
		for(auto entity : view)
		{
		    auto uuidComp = view.get<const UUIDComponent>(entity);
			if(uuidComp.Name == name)
			{
			    return std::make_shared<Entity>(entity, m_Entity.m_Scene);
			}
		}
		LOG_ERROR(std::format("Can't find Entity in Scene-tree with name of {}", name));
		return {};
	}

	std::optional<std::shared_ptr<Entity>> ScriptableEntity::GetEntity(const UUID &uuid)
	{
        auto view = m_Entity.m_Scene->m_Registry.view<const UUIDComponent>();
		for(auto entity : view)
		{
		    auto uuidComp = view.get<const UUIDComponent>(entity);
			if(uuidComp.Id == uuid)
			{
			    return std::make_shared<Entity>(entity, m_Entity.m_Scene);
			}
		}
		LOG_ERROR(std::format("Can't find Entity in Scene-tree with uuid of {}", (uint64_t)uuid));
		return {};
	}

	void ScriptableEntity::InternalInit()
	{
		Renderer = std::make_unique<RenderApi>(m_Entity.m_Scene->GetRenderer());
	}

	std::optional<Camera> ScriptableEntity::GetMainCamera()
	{
	    auto camView = m_Entity.m_Scene->m_Registry.view<CameraComponent, TransformComponent>();
		for(auto entity : camView)
		{
		    auto *cam = &camView.get<CameraComponent>(entity);
			auto *transform = &camView.get<TransformComponent>(entity);

			if(cam->IsMain)
			{
			    Camera camera;
				camera.cam = cam;
				camera.transform = transform;
				return camera;
			}
		}
		return {};
	}
}
