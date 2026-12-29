#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <cstdint>
#include <print>

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "AssetSystem.h"
#include "Log.h"

#include "Engine/vendor/utils_hpp/escapes.hpp"

#include "Render/Mesh.h"

namespace Sauce
{
	AssetSystem::AssetSystem()
	{
		p_Meshes.insert({CUBE_UUID, {{Shapes::CreateCubeMesh()}, "Cube"}});
		p_MeshCount ++;
		p_Meshes.insert({PLANE_UUID, {Shapes::CreatePlaneMesh(), "Plane"}});
		p_MeshCount++;
		p_Meshes.insert({CYLINDER_UUID, {Shapes::CreateCylinderMesh(), "Cylinder"}});
		p_MeshCount++;
	}

	AssetSystem::~AssetSystem()
	{
	}

	void AssetSystem::PushAssets(json j)
	{
		LOG_INFO("Pushing Assets");
		for(size_t i{}; i < j.size(); i++)
		{
			std::string path = j[i];
			Asset asset {GetTypeByPath(path), path};
			m_AssetsToLoad.push_back(asset);
		}
        }

        AssetType AssetSystem::GetTypeByPath(const std::string &path)
	{
		if(path.ends_with(".mesh.json")) return AssetType::MESH_JSON;
		else if(path.ends_with(".glb")) return AssetType::MESH_GLB;
		else if (path.ends_with(".pnd") || path.ends_with(".jpg") || path.ends_with(".pbm")) return AssetType::IMAGE;
		else return AssetType::ILLEGAL;
	}

	void AssetSystem::LoadAssets()
	{
		LOG_INFO("Loading Assets");
		for(auto a : m_AssetsToLoad)
		{
			switch (a.type)
			{
				case AssetType::MESH_JSON:
					break;
				case AssetType::MESH_GLB:
				{
					auto import = CreateImportFile(a.path);
					break;
				}
				case AssetType::IMAGE:
					p_Textures[p_TextureCount].texture = std::make_unique<Texture>(a.path, true, p_TextureCount + 1);
					p_Textures[p_TextureCount].name = a.path.substr(0, a.path.size() - EXTENSION_LENGTH);
	                LOG_INFO("loaded Image: " + p_Textures[p_TextureCount].name);
					p_TextureCount ++;
					break;
				default:
					break;
			}
		}
		m_AssetsToLoad.clear();
	}

	std::optional<std::unique_ptr<Import>> AssetSystem::CreateImportFile(const std::string &path)
	{
//in progress
		if(!std::filesystem::exists(path))
		{
			std::println("{} file to import is no valid file '{}'", Escapes::ColoredText("ERROR: ", Escapes::RED), path);
			return {};
		}

		Assimp::Importer importer;

		const aiScene * scene { importer.ReadFile(path, aiProcess_GenSmoothNormals | aiProcess_CalcTangentSpace | aiProcess_Triangulate | aiProcess_ImproveCacheLocality | aiProcess_SortByPType) };

		if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
		{
		    std::println("{} Assimp import failed: {}", Escapes::ColoredText("ERROR: ", Escapes::RED), importer.GetErrorString());
		    return {};
		}
		auto import = std::make_unique<Import>();

		if(scene->HasMeshes())
		{
			for(size_t i {}; i < scene->mNumMeshes; i++)
			{
				aiMesh *iMesh = scene->mMeshes[i];

				std::vector<int> indices;
				std::vector<Vertex> vertices;

				for(size_t i {}; i < iMesh->mNumFaces; i++)
				{
					for(size_t j {}; j < iMesh->mFaces[i].mNumIndices; j++)
						indices.push_back(iMesh->mFaces[i].mIndices[j]);
				}

				for(size_t i {}; i < iMesh->mNumVertices; i++)
				{
					Vertex v;
					v.x = iMesh->mVertices[i].x;
					v.y = iMesh->mVertices[i].y;
					v.z = iMesh->mVertices[i].z;

					v.nX = iMesh->mNormals[i].x;
					v.nY = iMesh->mNormals[i].y;
					v.nZ = iMesh->mNormals[i].z;

					if (iMesh->HasTextureCoords(0))
					{
					    v.u = iMesh->mTextureCoords[0][i].x;
					    v.v = iMesh->mTextureCoords[0][i].y;
					    v.w = iMesh->mTextureCoords[0][i].z;
					}
					else
					{
					    v.u = v.v = v.w = 0.0f;
					}


					vertices.push_back(v);
				}

				p_Meshes.insert({p_MeshCount, {std::make_unique<Mesh>(indices, vertices), iMesh->mName.C_Str()}});
				p_MeshCount ++;
			}
		}
		return import;
	}

	uint32_t AssetSystem::GetTextureSlotByName(const std::string &name)
	{
		for(auto &t : p_Textures)
		{
			if(t.second.name == name)
				return t.second.texture->GetSlot();
		}
		return 0;
	}

	json AssetSystem::GetAssetsJson()
	{
	    std::vector<std::string> paths;
	    for(const auto &t : p_Textures)
		{
		    paths.push_back(t.second.name);
		}

		for(const auto &m : p_Meshes)
		{
            paths.push_back(m.second.name);
		}

		json jPaths;
		for(uint32_t i{}; i < paths.size(); i++)
		    jPaths[i] = paths[i];

		return jPaths;
	}
}
