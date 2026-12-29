// noincludeformat

#include <cstdint>
#include <nlohmann/json.hpp>

#include <fstream>
#include <iostream>
#include <string>

#include "SceneSerializer.h"

#include "Core/AssetSystem.h"

#include "Core/UUID.h"
#include "Core/Log.h"
#include "ECS/Components.h"
#include "ECS/Entity.h"

#include "entt/entity/fwd.hpp"

using json = nlohmann::json;
namespace Sauce
{
    SceneSerializer::SceneSerializer(std::shared_ptr<Scene> scene)
        : m_Scene(scene)
    {}

    SceneSerializer::~SceneSerializer() {}

    void SceneSerializer::Serialze(const std::string &path) // SAVE
    {
    	LOG_INFO("Serializing Scene");
        json jScene;
        jScene["name"] = m_Scene->m_Name;
        jScene["id"] = (uint64_t)m_Scene->m_ID;

        auto view = m_Scene->m_Registry.view<UUIDComponent>();

        int i = 0;
        for(auto e : view)
        {
        int compCount = 0;
            //UUID
            if(auto *uuid = m_Scene->m_Registry.try_get<UUIDComponent>(e))
            {
                json jUUID;
                jUUID["id"] = UUID_CIDX;
                jUUID["values"][VIDX::CUUID::ID] = (uint64_t)uuid->Id;
                jUUID["values"][VIDX::CUUID::NAME] = uuid->Name;
				if(uuid->parent)
                	jUUID["values"][VIDX::CUUID::PARENT] = (uint64_t)uuid->parent.value();
				else
                	jUUID["values"][VIDX::CUUID::PARENT] = UUID_NULL;
				if(uuid->childeren.size() > 0)
				{
					for(size_t i{}; i < uuid->childeren.size(); i++)
					{
						jUUID["values"][VIDX::CUUID::CHILDEREN][i] = (uint64_t)uuid->childeren[i];
					}
				}
				else
					jUUID["values"][VIDX::CUUID::CHILDEREN] = json::array();
                jScene["objects"][i]["components"][compCount] = jUUID;
                compCount ++;
            }

            //Transform
            if(auto *tc = m_Scene->m_Registry.try_get<TransformComponent>(e))
            {
                json jTransform;
                jTransform["id"] = TRANSFORM_CIDX;
                jTransform["values"][VIDX::CTransform::TRANSFORM_X] = tc->Translation.x;
                jTransform["values"][VIDX::CTransform::TRANSFORM_Y] = tc->Translation.y;
                jTransform["values"][VIDX::CTransform::TRANSFORM_Z] = tc->Translation.z;

                jTransform["values"][VIDX::CTransform::ROTATION_X] = tc->Rotation.x;
                jTransform["values"][VIDX::CTransform::ROTATION_Y] = tc->Rotation.y;
                jTransform["values"][VIDX::CTransform::ROTATION_Z] = tc->Rotation.z;

                jTransform["values"][VIDX::CTransform::SCALE_X] = tc->Scale.x;
                jTransform["values"][VIDX::CTransform::SCALE_Y] = tc->Scale.y;
                jTransform["values"][VIDX::CTransform::SCALE_Z] = tc->Scale.z;

                jScene["objects"][i]["components"][compCount] = jTransform;
                compCount ++;
            }

            //Script
            if(auto *sc = m_Scene->m_Registry.try_get<Script>(e))
            {
                json jScript;
                jScript["id"] = SCRIPT_CIDX;
                jScript["values"][VIDX::CScript::NAME] = sc->ScriptName;
                jScript["values"][VIDX::CScript::PATH] = sc->ScriptPath;
                jScene["objects"][i]["components"][compCount] = jScript;
                compCount ++;
            }

            //Camera
            if(auto *cc = m_Scene->m_Registry.try_get<CameraComponent>(e))
            {
                json jCamera;
                jCamera["id"] = CAMERA_CIDX;
                jCamera["values"][VIDX::CCamera::FOV] = cc->FOV;
                jCamera["values"][VIDX::CCamera::WIDHT] = cc->Width;
                jCamera["values"][VIDX::CCamera::HEIGHT] = cc->Height;
                jCamera["values"][VIDX::CCamera::IS_MAIN] = cc->IsMain;
                jCamera["values"][VIDX::CCamera::IS_ADJUSTABLE] = cc->IsAdjustable;

                jScene["objects"][i]["components"][compCount] = jCamera;
                compCount ++;
            }

            //MeshInstance
            if(auto *mc = m_Scene->m_Registry.try_get<MeshInstance>(e))
            {
                json jMesh;
                jMesh["id"] = MESH_INSTANCE_CIDX;
                jMesh["values"][VIDX::CMesh::IS_VISIBLE] = mc->IsVisible;
                jMesh["values"][VIDX::CMesh::ID] = mc->meshId;
                jScene["objects"][i]["components"][compCount] = jMesh;
                compCount ++;
            }

            //Texture
            if(auto *tc = m_Scene->m_Registry.try_get<TextureComponent>(e))
            {
                std::println("texture found");
            	json jTexture;
            	jTexture["id"] = TEXTURE_CIDX;
            	jTexture["values"][VIDX::CTexture::SLOT] = tc->slot;
            	jTexture["values"][VIDX::CTexture::PATH] = tc->path;
            	jScene["objects"][i]["components"][compCount] = jTexture;
            	compCount ++;
            }

            i++;
        }
        jScene["assets"] = m_Scene->p_AssetSystem->GetAssetsJson();
        std::ofstream f(path);
        if(!f.is_open())
        {
            std::cerr << "failed to open file: " << path << '\n';
            return;
        }
        f << jScene;
        f.close();
        std::cout << "wrote to file\n";
    }

    void SceneSerializer::AttachComponent(json component, Entity *entity)
    {
        switch(component["id"].get<int>())
        {
            case SCRIPT_CIDX:
            {
                entity->AddComponent<Script>();
                entity->GetComponent<Script>().ScriptName = component["values"][VIDX::CScript::NAME];
                entity->GetComponent<Script>().ScriptPath = component["values"][VIDX::CScript::PATH];
                break;
            }
            case CAMERA_CIDX:
            {
                entity->AddComponent<CameraComponent>();
                CameraComponent c;
                c.FOV = component["values"][VIDX::CCamera::FOV];
                c.Width = component["values"][VIDX::CCamera::WIDHT];
                c.Height = component["values"][VIDX::CCamera::HEIGHT];
                c.IsMain = component["values"][VIDX::CCamera::IS_MAIN];
                c.IsAdjustable = component["values"][VIDX::CCamera::IS_ADJUSTABLE];
                c.Up = {0, 1, 0};
                entity->GetComponent<CameraComponent>() = c;
                break;
            }
            case TRANSFORM_CIDX:
            {
                auto [px, py, pz, rx, ry, rz, sx, sy, sz] = component["values"].get<std::array<float, 9>>();
                entity->AddComponent<TransformComponent>();
                entity->GetComponent<TransformComponent>().Translation = {px, py, pz};
                entity->GetComponent<TransformComponent>().Rotation = {rx, ry, rz};
                entity->GetComponent<TransformComponent>().Scale = {sx, sy, sz};
                break;
            }
            case MESH_INSTANCE_CIDX:
            {
                entity->AddComponent<MeshInstance>();
                entity->GetComponent<MeshInstance>().IsVisible = component["values"][VIDX::CMesh::IS_VISIBLE];
                UUID meshId {component["values"][VIDX::CMesh::ID]};
                entity->GetComponent<MeshInstance>().meshId = meshId;
                break;
            }
            case UUID_CIDX:
            {
                entity->AddComponent<UUIDComponent>();
                entity->GetComponent<UUIDComponent>().Id = (UUID)component["values"][VIDX::CUUID::ID].get<uint64_t>();
                entity->GetComponent<UUIDComponent>().Name = component["values"][VIDX::CUUID::NAME].get<std::string>();
				if(component["values"][VIDX::CUUID::PARENT] != UUID_NULL)
				{
					entity->GetComponent<UUIDComponent>().parent = component["values"][VIDX::CUUID::PARENT].get<uint64_t>();
				}
				if(component["values"][VIDX::CUUID::CHILDEREN].size() > 0)
				{
					for(size_t i {}; i < component["values"][VIDX::CUUID::CHILDEREN].size(); i++)
					{
						entity->GetComponent<UUIDComponent>().childeren.push_back(component["values"][VIDX::CUUID::CHILDEREN][i].get<uint64_t>());
					}
				}
            }
            case TEXTURE_CIDX:
            {
            	entity->AddComponent<TextureComponent>();
            	entity->GetComponent<TextureComponent>().slot = component["values"][VIDX::CTexture::SLOT].get<uint32_t>();
            	entity->GetComponent<TextureComponent>().path = component["values"][VIDX::CTexture::PATH].get<std::string>();
                break;
            }
            default:
                break;
        }
    }

    void SceneSerializer::Deserialze(const std::string &path) // LOAD
    {
    	LOG_INFO("Deserializing Scene '" + path + "'");
        std::ifstream f(path);
        json jScene;
        f >> jScene;

        m_Scene->m_Name = jScene["name"];
        m_Scene->m_ID = (UUID) jScene["id"].get<uint64_t>();

        for(auto o : jScene["objects"])
        {
            auto e{m_Scene->CreateEntity()};
            for(auto c : o["components"])
            {
                AttachComponent(c, e.get());
            }
        }
		m_Scene->p_AssetSystem->PushAssets(jScene["assets"]);
    }
}
