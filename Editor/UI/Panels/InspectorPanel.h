#pragma once

#include "Editor/UI/Core/Context.h"

#include "Editor/UI/Panels/Panel.h"

class InspectorPanel : public Panel
{
public:
	InspectorPanel(EditorContext &ctx);
	void OnImGui() override;
	void OnUpdate() override;

	void DrawComponent(int idx, entt::entity e);
	bool HasComponentType(int idx, entt::entity e);
	void AddComponent(int idx, entt::entity e);
	void RemoveComponent(int idx, entt::entity e);
};
