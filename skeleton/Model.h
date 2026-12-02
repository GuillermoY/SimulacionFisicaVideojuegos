
#pragma once
#ifndef MODEL_H
#define MODEL_H

#include <string>
#include <vector>
#include <unordered_map>
#include <map>

#include "Mesh.h"

#include <assimp/scene.h>
#include <PxPhysicsAPI.h>

class Model
{
public:
    struct CarInfo
    {
        std::string prefix;

        physx::PxVec3 position;
        physx::PxVec3 direction;

        physx::PxQuat rotation;

        float angle = 0.0f;
    };

    struct CollectionInfo
    {
        std::string name;

        float angle = 0.0f;
    };

    Model() = default;
    ~Model();

    bool Load(const std::string& path);

    void Draw() const;

    bool IsLoaded() const
    {
        return m_loaded;
    }

    bool Model::HasGroup(const std::string& name) const
    {
        for (const Mesh& mesh : m_meshes)
        {
            if (mesh.GetCodeName() == name)
                return true;
        }

        return false;
    }

    
    void MoveGroupsWithPrefix(
        const std::string& prefix,
        const physx::PxVec3& position
    );

    void RotateGroupsWithPrefix(
        const std::string& prefix,
        float degrees
    );

    const std::vector<CarInfo>& GetCarsInfo() const
    {
        return m_carsInfo;
    }


    physx::PxTriangleMesh* CreateTriangleMesh(
        physx::PxPhysics* physics,
        physx::PxCooking* cooking
    ) const;

    void GetCollisionGeometry(std::vector<physx::PxVec3>& vertices, std::vector<unsigned int>& indices) const;
    void GetGroupCollisionGeometry(
        const std::string& prefix,
        std::vector<std::vector<physx::PxVec3>>& vertices,
        std::vector<std::vector<unsigned int>>& indices
    ) const;

private:
    std::vector<Mesh> m_meshes;

    // Guardamos las texturas para liberarlas al destruir el modelo.
    std::vector<Texture*> m_textures;

    std::map<std::string, Texture*> m_loadedTextures;

    std::string m_directory;

    bool m_loaded = false;

    void ProcessNode(
        const aiNode* node,
        const aiScene* scene,
        const aiMatrix4x4& parentTransform
    );

    Mesh Model::ProcessMesh(
        const aiMesh* mesh,
        const aiScene* scene,
        const aiMatrix4x4& nodeTransform,
        const std::string& nodeName
    );

    Texture* LoadMaterialTexture(
        const aiMaterial* material,
        aiTextureType type
    );

    void Model::LoadOBJMetadata(const std::string& path);

    std::vector<CarInfo> m_carsInfo;

    std::vector<CollectionInfo> m_collections;
};

#endif
