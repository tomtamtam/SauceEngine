#include "InspectorPanel.h"

#include "Editor/Shared/ComponentHelpers.h"
#include "Editor/Shared/Shared.h"

#include "Editor/UI/Core/Context.h"

#include "Editor/UI/Panels/Panel.h"

#include "glm/gtc/type_ptr.hpp"
#include "misc/cpp/imgui_stdlib.h"

InspectorPanel::InspectorPanel(EditorContext &ctx)
	: Panel(ctx, "AssetBrowserPanel")
{}

const std::unordered_map<int, std::string> COMPONENT_MAP =
{
    {TRANSFORM_CIDX, "Transform"},
    {CAMERA_CIDX, "Camera"},
    {MESH_INSTANCE_CIDX, "Mesh Instance"},
    {SCRIPT_CIDX, "Script"},
    {TEXTURE_CIDX, "Texture"}
};

void InspectorPanel::DrawComponent(int idx, entt::entity e)
{
    switch (idx)
    {
    case TRANSFORM_CIDX:
    {
        auto &t = EditorHelpers::GetComponent<Sauce::TransformComponent>(m_Ctx.scene->m_Registry, e);
        ImGui::DragFloat3("Position", glm::value_ptr(t.Translation), 0.05f);
        ImGui::DragFloat3("Rotation", glm::value_ptr(t.Rotation), 0.5f, -360.0f, 360.0f);
        ImGui::DragFloat3("Scale", glm::value_ptr(t.Scale), 0.05f, 0.001f, 100.0f);
        break;
    }
    case CAMERA_CIDX:
    {
        auto &c = EditorHelpers::GetComponent<Sauce::CameraComponent>(m_Ctx.scene->m_Registry, e);
        ImGui::DragFloat("FOV", &c.FOV, 0.05f);
        ImGui::DragInt("Width", (int*)&c.Width, 1);
        ImGui::DragInt("Height", (int*)&c.Height, 1);
        ImGui::Checkbox("Main", &c.IsMain);
        ImGui::Checkbox("Adjustable", &c.IsAdjustable);
        break;
    }
    case MESH_INSTANCE_CIDX:
    {
		if(!EditorHelpers::HasComponent<Sauce::MeshInstance>(m_Ctx.scene->m_Registry, e))
			break;

		std::vector<const char*> meshNames(m_Ctx.scene->p_AssetSystem->p_MeshCount);
		for (size_t i = 0; i < m_Ctx.scene->p_AssetSystem->p_MeshCount; i++)
		    meshNames[i] = m_Ctx.scene->p_AssetSystem->p_Meshes[i].name.c_str();

		auto& meshInstance {EditorHelpers::GetComponent<Sauce::MeshInstance>(m_Ctx.scene->m_Registry, e)};
		int meshIdx {static_cast<int>(meshInstance.meshId)};
		
		ImGui::Text("Mesh Instance");
		if (ImGui::Combo("Mesh", &meshIdx, meshNames.data(), static_cast<int>(meshNames.size()), 20))
		{
		    meshInstance.meshId = static_cast<uint32_t>(meshIdx);
		}
		ImGui::Checkbox("Visible", &meshInstance.IsVisible);
		break;
    }
    case SCRIPT_CIDX:
    {
		auto &script = EditorHelpers::GetComponent<Sauce::Script>(m_Ctx.scene->m_Registry, e);
		ImGui::InputText("Class Name", &script.ScriptName);
		ImGui::InputText("Dll Path", &script.ScriptPath);
        break;
    }
    case TEXTURE_CIDX:
    {
        auto &texture = EditorHelpers::GetComponent<Sauce::TextureComponent>(m_Ctx.scene->m_Registry, e);
        ImGui::Text("Text");
        ImGui::InputText("Texture Path", &texture.path);
        break;
    }
    default:
        break;
    }
}

bool InspectorPanel::HasComponentType(int idx, entt::entity e)
{
    switch (idx)
    {
    case TRANSFORM_CIDX:
        return EditorHelpers::HasComponent<Sauce::TransformComponent>(m_Ctx.scene->m_Registry, e);
    case CAMERA_CIDX:
        return EditorHelpers::HasComponent<Sauce::CameraComponent>(m_Ctx.scene->m_Registry, e);
    case MESH_INSTANCE_CIDX:
        return EditorHelpers::HasComponent<Sauce::MeshInstance>(m_Ctx.scene->m_Registry, e);
    case SCRIPT_CIDX:
        return EditorHelpers::HasComponent<Sauce::Script>(m_Ctx.scene->m_Registry, e);
    case TEXTURE_CIDX:
        return EditorHelpers::HasComponent<Sauce::TextureComponent>(m_Ctx.scene->m_Registry, e);
    default:
        return false;
    }
}

void InspectorPanel::AddComponent(int idx, entt::entity e)
{
    m_Ctx.console.Put(MessageType::INFO, std::format("Added Component '{}' to '{}'", COMPONENT_MAP.at(idx), m_Ctx.scene->m_Registry.get<Sauce::UUIDComponent>(e).Name));
    switch (idx)
    {
    case TRANSFORM_CIDX:
        m_Ctx.commandStack.Execute<AddComponentCommand<Sauce::TransformComponent>>(
            Sauce::Entity(e, m_Ctx.scene.get()));
        break;
    case CAMERA_CIDX:
        m_Ctx.commandStack.Execute<AddComponentCommand<Sauce::CameraComponent>>(
            Sauce::Entity(e, m_Ctx.scene.get()));
        break;
    case MESH_INSTANCE_CIDX:
        m_Ctx.commandStack.Execute<AddComponentCommand<Sauce::MeshInstance>>(
            Sauce::Entity(e, m_Ctx.scene.get()));
        break;
    case SCRIPT_CIDX:
        m_Ctx.commandStack.Execute<AddComponentCommand<Sauce::Script>>(
            Sauce::Entity(e, m_Ctx.scene.get()));
		EditorHelpers::GetComponent<Sauce::Script>(m_Ctx.scene->m_Registry, e).ScriptPath = "./libGame.so";
        break;
    case TEXTURE_CIDX:
        m_Ctx.commandStack.Execute<AddComponentCommand<Sauce::TextureComponent>>(
            Sauce::Entity(e, m_Ctx.scene.get()));
        break;
    default:
        break;
    }
}

void InspectorPanel::RemoveComponent(int idx, entt::entity e)
{
    m_Ctx.console.Put(MessageType::INFO, std::format("Removed Component '{}' from '{}'", COMPONENT_MAP.at(idx), m_Ctx.scene->m_Registry.get<Sauce::UUIDComponent>(e).Name));
    switch (idx)
    {
    case TRANSFORM_CIDX:
        m_Ctx.commandStack.Execute<RemoveComponentCommand<Sauce::TransformComponent>>(
            Sauce::Entity(e, m_Ctx.scene.get()));
        break;
    case CAMERA_CIDX:
        m_Ctx.commandStack.Execute<RemoveComponentCommand<Sauce::CameraComponent>>(
            Sauce::Entity(e, m_Ctx.scene.get()));
        break;
    case MESH_INSTANCE_CIDX:
        m_Ctx.commandStack.Execute<RemoveComponentCommand<Sauce::MeshInstance>>(
            Sauce::Entity(e, m_Ctx.scene.get()));
        break;
    case SCRIPT_CIDX:
        m_Ctx.commandStack.Execute<RemoveComponentCommand<Sauce::Script>>(
            Sauce::Entity(e, m_Ctx.scene.get()));
        break;
    case TEXTURE_CIDX:
        m_Ctx.commandStack.Execute<RemoveComponentCommand<Sauce::TextureComponent>>(
            Sauce::Entity(e, m_Ctx.scene.get()));
        break;
    default:
        break;
    }
}

void InspectorPanel::OnImGui()
{
   ImGui::Begin("Inspector", &open);
       if(EditorHelpers::HasComponent<Sauce::UUIDComponent>(m_Ctx.scene->m_Registry, m_Ctx.entity))
       {
           auto &uuid = EditorHelpers::GetComponent<Sauce::UUIDComponent>(m_Ctx.scene->m_Registry, m_Ctx.entity);
           ImGui::Text("Name: %s", uuid.Name.c_str());
           ImGui::Text("UUID: %s", std::to_string((uint64_t)uuid.Id).c_str());
        if (uuid.parent)
        {
            auto *parent = EditorHelpers::GetComponentByUUID<Sauce::UUIDComponent>(m_Ctx.scene->m_Registry, *uuid.parent);
            ImGui::Text("Parent: [name] %s [uuid] %s", parent ? parent->Name.c_str() : "<missing>", std::to_string(static_cast<uint64_t>(*uuid.parent)).c_str());
        }
           	ImGui::Separator();
           	ImGui::Text("Components:");

            for(int i = 0; i < COMPONENT_MAP.size(); i++)
            if (HasComponentType(i, m_Ctx.entity))
           	{
                ImGui::PushID(i);
                const bool expanded = ImGui::CollapsingHeader(COMPONENT_MAP.at(i).c_str(), ImGuiTreeNodeFlags_DefaultOpen);
                if (ImGui::IsItemClicked(ImGuiMouseButton_Left))
                    ImGui::OpenPopup("Component Actions");

                if(ImGui::BeginPopup("Component Actions"))
                {
                    if (ImGui::MenuItem("Delete"))
                    {
                        RemoveComponent(i, m_Ctx.entity);
                        ImGui::EndPopup();
                        ImGui::PopID();
                        continue;
                    }
                    ImGui::EndPopup();
                }

                if (expanded)
                {
                    DrawComponent(i, m_Ctx.entity);
                }
                ImGui::PopID();
           	}

           	ImGui::Separator();
           	if(ImGui::Button("Add Component"))
           	{
               	ImGui::OpenPopup("Add Component");
           	}

           	if(ImGui::BeginPopup("Add Component"))
           	{
           	    for(int i = 0; i < COMPONENT_MAP.size(); i++)
           	    {
           	        if(ImGui::Button(COMPONENT_MAP.at(i).c_str()))
           	        {
           	            AddComponent(i, m_Ctx.entity);
           	            ImGui::CloseCurrentPopup();
           	        }
           	    }
           	    ImGui::EndPopup();
           	}
       }
   ImGui::End();
}

void InspectorPanel::OnUpdate()
{
}
