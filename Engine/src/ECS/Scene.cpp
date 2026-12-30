#include <nlohmann/json.hpp>
#include <print>

#include <iostream>
#include <memory>
#include <string>

#include "Scene.h"

#include "Core/Log.h"
#include "Core/ScriptEngine.h"

#include "ECS/Components.h"
#include "ECS/Entity.h"
#include "ECS/ScriptableEntity.h"

#include "Render/IRenderer.h"
#include "Render/Texture.h"

#include "glm/trigonometric.hpp"

#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_float4x4.hpp"

using json = nlohmann::json;

namespace Sauce
{

    Scene::Scene(std::shared_ptr<IRenderer> renderer, std::shared_ptr<InputSystem> inputSystem)
        : m_Renderer(std::move(renderer)), m_InputSystem(inputSystem)
    {
        entt::entity entity = m_Registry.create();
    }

    Scene::~Scene()
    {}

    std::shared_ptr<Entity> Scene::CreateEntity()
    {
    	auto e { std::make_shared<Entity>(m_Registry.create(), this)};
    	e->AddComponent<UUIDComponent>();
    	e->AddComponent<TransformComponent>();
        return e;
    }

	std::shared_ptr<Entity> Scene::CreateEntity(const std::string &name)
    {
        auto e { std::make_shared<Entity>(m_Registry.create(), this)};
        e->AddComponent<UUIDComponent>(name);
    	e->AddComponent<TransformComponent>();
        return e;
    }

    void Scene::Init()
    {
		LOG_INFO("Scene Init");
        auto scriptView = m_Registry.view<Script>();
        for (auto entity : scriptView)
        {
            auto& script = scriptView.get<Script>(entity);

            if (script.ScriptName.empty() || script.ScriptPath.empty())
            {
				std::println("invalid script");
            	continue;
            }

			auto handle = ScriptEngine::LoadScript(script.ScriptName, script.ScriptPath);
			script = ScriptEngine::AttachScript(handle, script.ScriptName, script.ScriptPath);
			script.Instance->m_Entity = Entity{entity, this};
			script.Instance->Input = m_InputSystem;
			LOG_INFO(script.Instance->Input? "Instance.Input" : "Instance.Input = NULL");
			LOG_INFO(m_InputSystem? "Scene.Input" : "Scene.Input = NULL");

			scriptView->get(entity).Instance->InternalInit();
			scriptView->get(entity).Instance->OnInit();
        }
    }

    void Scene::Start()
    {
        auto scriptView = m_Registry.view<Script>();
        for(auto entity : scriptView)
        {
            scriptView->get(entity).Instance->OnStart();
        }
    }

    void Scene::Update(float dt)
    {
        //Script Update
        auto scriptView = m_Registry.view<Script>();
        for(auto entity : scriptView)
        {
            scriptView->get(entity).Instance->OnUpdate(dt);
        }

        bool foundMainCam {false};
        //main cam
        Camera camera;
        auto camView = m_Registry.view<CameraComponent, TransformComponent>();
        for(auto entity : camView)
        {
            auto *cam = &camView.get<const CameraComponent>(entity);

            float width = m_Renderer->GetWinWidth(), height = m_Renderer->GetWinHeight();
            if(cam->IsAdjustable)
            {
                if(cam->Width != width)
                    cam->Width = width;
                if(cam->Height != height)
                    cam->Height = height;
            }

            if(cam->IsMain)
            {
                auto *transform = &m_Registry.get<TransformComponent>(entity);

                camera.cam = cam;
                camera.transform = transform;
                foundMainCam = true;
            }
        }
		if(!foundMainCam)
			return;

        //meshes
        auto textured = m_Registry.view<const MeshInstance, const TransformComponent, const TextureComponent>();
        auto unTextured = m_Registry.view<const MeshInstance, const TransformComponent>(entt::exclude_t<TextureComponent>());

        for(auto entity : textured)
        {
            auto &mesh = textured.get<const MeshInstance>(entity);
            auto *meshRef = p_AssetSystem->p_Meshes.at(mesh.meshId).mesh.get();
            if(!meshRef) continue;
            auto &texture = textured.get<const TextureComponent>(entity);
            auto &transform = textured.get<const TransformComponent>(entity);

            p_AssetSystem->p_Textures[texture.slot].texture->Bind();

            m_Renderer->Submit(m_Registry.get<TransformComponent>(entity), camera, *meshRef);
        }

        for(auto entity : unTextured)
        {
            auto &mesh = unTextured.get<const MeshInstance>(entity);
            auto *meshRef = p_AssetSystem->p_Meshes.at(mesh.meshId).mesh.get();
            if(!meshRef) continue;
            auto &texture = unTextured.get<const TextureComponent>(entity);
            auto transform = unTextured.get<const TransformComponent>(entity);

            p_AssetSystem->p_Textures[texture.slot].texture->Bind();

            m_Renderer->Submit(transform, camera, *meshRef);
        }
    }

    std::shared_ptr<InputSystem> Scene::GetInputSystem()
    {
        return m_InputSystem;
    }

    void Scene::SetInputSystem(std::shared_ptr<InputSystem> inputSystem)
    {
    	m_InputSystem = inputSystem;
    }

    std::shared_ptr<IRenderer> Scene::GetRenderer()
    {
    	return m_Renderer;
    }
}
