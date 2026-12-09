#pragma once

#include "ECS/Components.h"

#include "entt/entt.hpp"

namespace EditorHelpers
{
	template<typename T>
	T &GetComponent(entt::registry &registry, entt::entity entity)
	{
		return registry.get<T>(entity);
	}

	template<typename T>
	bool HasComponent(entt::registry &registry, entt::entity entity)
	{
		return registry.all_of<T>(entity);
	}

	template<typename T>
	T *GetComponentByUUID(entt::registry &registry, Sauce::UUID uuid)
	{
		auto view = registry.view<Sauce::UUIDComponent, T>();
		for (auto entity : view)
		{
			if (GetComponent<Sauce::UUIDComponent>(registry, entity).Id == uuid)
			{
				return &GetComponent<T>(registry, entity);
			}
		}
		return nullptr;
	}

	template<typename T>
	void DuplicateComponent(entt::registry &registry, entt::entity source, entt::entity destination)
	{
		registry.emplace_or_replace<T>(destination, GetComponent<T>(registry, source));
	}
}
