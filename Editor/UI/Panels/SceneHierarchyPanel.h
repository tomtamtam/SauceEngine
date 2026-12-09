#pragma once

#include "Editor/UI/Core/Context.h"

#include "Editor/UI/Panels/Panel.h"

class SceneHierarchyPanel : public Panel
{
public:
	SceneHierarchyPanel(EditorContext &ctx);
	void OnImGui() override;
	void OnUpdate() override;

private:
	bool m_RequestChild;
	char m_TextBuffer[100];
};
