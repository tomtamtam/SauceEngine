#pragma once

#include <memory>
#include <optional>
#include <string>

#include "Core/Log.h"

#include "Core/UUID.h"
#include "ECS/Entity.h"

#include "Input/InputSystem.h"

#include "Render/IRenderer.h"

namespace Sauce
{
	class RenderApi
	{
	public:
		RenderApi(std::shared_ptr<IRenderer> renderer)
			: m_Renderer(renderer)
		{}

        inline void Submit(const glm::mat4 &transform, Camera &cam, const Mesh &mesh)
		{
			m_Renderer->Submit(transform, cam, mesh);
		}
	private:
		std::shared_ptr<IRenderer> m_Renderer;
	};

	struct TransformComponent;
	class Scene;

    class ScriptableEntity
    {
    public:
        virtual ~ScriptableEntity() = default;

        void InternalInit();

        virtual void OnInit(){}
        virtual void OnStart(){}
        virtual void OnUpdate(float dt){}
        virtual void OnDraw(){}
        virtual void OnDestroy(){}

        template<typename T>
        T &GetComponent()
        {
            return m_Entity.GetComponent<T>();
        }

        template<typename T>
        bool HasComponent()
        {
            return m_Entity.HasComponent<T>();
        }

        template<typename T, typename... Args>
        void AddComponent(Args&&... args)
        {
            m_Entity.AddComponent<T>(args...);
        }

        template<typename T>
        void RemoveComponent()
        {
        	m_Entity.RemoveComponent<T>();
        }

        std::optional<std::shared_ptr<Entity>> GetEntity(const std::string &name);
        std::optional<std::shared_ptr<Entity>> GetEntity(const UUID &uuid);

        std::shared_ptr<Entity> CreateEntity();
        std::shared_ptr<Entity> CreateEntity(const std::string &name);
        std::optional<Camera> GetMainCamera();

        inline TransformComponent &Transform() { return m_Entity.Transform(); }
        inline std::string GetName() {return m_Entity.Name(); }
        inline void DebugLog(const std::string &msg) { LOG_DEBUG(msg); }

        std::shared_ptr<InputSystem> Input;
		std::unique_ptr<RenderApi> Renderer;
    private:
        Entity m_Entity;

        friend class Scene;
    };
}
