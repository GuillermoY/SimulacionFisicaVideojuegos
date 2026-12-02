
#include "Model.h"

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <filesystem>


#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

#include <iostream>

Model::~Model()
{
    for (Texture* texture : m_textures)
    {
        delete texture;
    }

    m_textures.clear();
}

bool Model::Load(const std::string& path)
{
    Assimp::Importer importer;

    const aiScene* scene = importer.ReadFile(
        path,
        aiProcess_Triangulate |
        aiProcess_GenSmoothNormals |
        aiProcess_FlipUVs |
        aiProcess_JoinIdenticalVertices
    );

    if (!scene || !scene->mRootNode ||
        (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE))
    {
        std::cout << "Error Assimp: "
            << importer.GetErrorString() << std::endl;

        return false;
    }

    size_t separator = path.find_last_of("/\\");

    if (separator != std::string::npos)
        m_directory = path.substr(0, separator);
    else
        m_directory = ".";


    LoadOBJMetadata(path);

    ProcessNode(scene->mRootNode, scene, aiMatrix4x4());

    m_loaded = true;

    return true;
}

void Model::ProcessNode(
    const aiNode* node,
    const aiScene* scene,
    const aiMatrix4x4& parentTransform)
{
    aiMatrix4x4 globalTransform = parentTransform * node->mTransformation;

    for (unsigned int i = 0; i < node->mNumMeshes; i++)
    {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];

        m_meshes.push_back(
            ProcessMesh(mesh, scene, globalTransform, node->mName.C_Str())
        );
    }

    for (unsigned int i = 0; i < node->mNumChildren; i++)
    {
        ProcessNode(
            node->mChildren[i],
            scene,
            globalTransform
        );
    }

//std::string nodeName = node->mName.C_Str();
//    if (nodeName.rfind("Car.", 0) == 0)
//    {
//        aiVector3D scaling;
//        aiVector3D position;
//        aiQuaternion rotation;
//
//        globalTransform.Decompose(
//            scaling,
//            rotation,
//            position
//        );
//        aiVector3D forward(0, 0, 1);
//
//        aiVector3D origin =
//            globalTransform * aiVector3D(0, 0, 0);
//
//        aiVector3D front =
//            globalTransform * forward;
//
//        forward = front - origin;
//
//        // No queremos movimiento vertical.
//        forward.y = 0.0f;
//
//        if (forward.Length() > 0.0001f)
//            forward.Normalize();
//
//        CarInfo info;
//
//        info.prefix = nodeName;
//
//        info.position = physx::PxVec3(
//            position.x,
//            position.y,
//            position.z
//        );
//
//        info.direction = physx::PxVec3(
//            forward.x,
//            forward.y,
//            forward.z
//        );
//
//
//        info.rotation = physx::PxQuat(
//            rotation.x,
//            rotation.y,
//            rotation.z,
//            rotation.w
//        );
//
//        m_carsInfo.push_back(info);
//    }
}

Mesh Model::ProcessMesh(const aiMesh* mesh, const aiScene* scene, const aiMatrix4x4& nodeTransform, const std::string& nodeName) 
{
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    for (unsigned int i = 0; i < mesh->mNumVertices; i++)
    {
        Vertex vertex;

        // 1. Multiplicamos el vértice por la matriz de transformación local del nodo
        aiVector3D localPos = nodeTransform * mesh->mVertices[i];

        vertex.Position = physx::PxVec3(
            localPos.x,
            localPos.y,
            localPos.z
        );

        if (mesh->HasNormals())
        {
            // Las normales solo se rotan, no se trasladan
            aiMatrix3x3 normalMatrix(nodeTransform);
            aiVector3D localNormal = normalMatrix * mesh->mNormals[i];
            localNormal.Normalize();

            vertex.Normal = physx::PxVec3(
                localNormal.x,
                localNormal.y,
                localNormal.z
            );
        }
        else
        {
            vertex.Normal = physx::PxVec3(0, 1, 0);
        }

        if (mesh->mTextureCoords[0])
        {
            vertex.TexCoords = physx::PxVec2(
                mesh->mTextureCoords[0][i].x,
                mesh->mTextureCoords[0][i].y
            );
        }
        else
        {
            vertex.TexCoords = physx::PxVec2(0, 0);
        }

        vertices.push_back(vertex);
    }

    for (unsigned int i = 0; i < mesh->mNumFaces; i++)
    {
        const aiFace& face = mesh->mFaces[i];

        for (unsigned int j = 0; j < face.mNumIndices; j++)
        {
            indices.push_back(face.mIndices[j]);
        }
    }

    Texture* texture = nullptr;

    aiColor3D diffuseColor(1.0f, 1.0f, 1.0f);

    if (mesh->mMaterialIndex < scene->mNumMaterials)
    {
        aiMaterial* material =
            scene->mMaterials[mesh->mMaterialIndex];

        // Obtener color del material (.mtl)
        material->Get(
            AI_MATKEY_COLOR_DIFFUSE,
            diffuseColor
        );

        // Obtener textura si existe
        texture = LoadMaterialTexture(
            material,
            aiTextureType_DIFFUSE
        );
    }

    physx::PxVec3 color(
        diffuseColor.r,
        diffuseColor.g,
        diffuseColor.b
    );

    std::string collectionName = nodeName;

    if (collectionName.empty())
        collectionName = mesh->mName.C_Str();

    return Mesh(collectionName, vertices, indices, texture, color);
}

Texture* Model::LoadMaterialTexture(
    const aiMaterial* material,
    aiTextureType type
)
{
    if (material->GetTextureCount(type) == 0)
        return nullptr;

    aiString texturePath;

    if (material->GetTexture(type, 0, &texturePath) != AI_SUCCESS)
        return nullptr;

    std::string path = texturePath.C_Str();

    // De momento no soportamos texturas incrustadas.
    if (!path.empty() && path[0] == '*')
    {
        std::cout << "Textura incrustada no soportada: "
            << path << std::endl;

        return nullptr;
    }

    std::filesystem::path textureFile(path);

    if (textureFile.is_relative())
    {
        textureFile = std::filesystem::path(m_directory) / textureFile;
    }

    std::string fullPath = textureFile.lexically_normal().string();

    auto it = m_loadedTextures.find(fullPath);

    if (it != m_loadedTextures.end())
        return it->second;

    Texture* texture = new Texture();

    if (!texture->Load(fullPath))
    {
        delete texture;
        return nullptr;
    }

    m_textures.push_back(texture);
    m_loadedTextures[fullPath] = texture;

    return texture;
}

void Model::Draw() const
{
    if (!m_loaded)
        return;

    for (const Mesh& mesh : m_meshes)
    {
        mesh.Draw();
    }
}


void Model::RotateGroupsWithPrefix(
    const std::string& prefix,
    float degrees)
{
    for (Mesh& mesh : m_meshes)
    {
        if (mesh.GetCodeName().find(prefix) == 0)
        {
            mesh.SetGroupRotation(degrees);
        }
    }
}

void Model::MoveGroupsWithPrefix(
    const std::string& prefix,
    const physx::PxVec3& position)
{
    for (Mesh& mesh : m_meshes)
    {
        if (mesh.GetCodeName().find(prefix) == 0)
        {
            mesh.SetGroupPosition(position);
        }
    }
}

void Model::LoadOBJMetadata(const std::string& path)
{
    m_collections.clear();

    std::ifstream file(path);

    if (!file.is_open())
        return;

    std::string line;

    while (std::getline(file, line))
    {
        size_t pos = line.find("#Collection:");

        if (pos == std::string::npos)
            continue;

        std::string value = line.substr(
            pos + std::string("#Collection:").size()
        );

        size_t first = value.find_first_not_of(" \t");

        if (first == std::string::npos)
            continue;

        value = value.substr(first);

        CollectionInfo info;

        size_t lastSpace = value.find_last_of(" \t");

        if (lastSpace != std::string::npos)
        {
            std::string possibleAngle = value.substr(lastSpace + 1);

            try
            {
                size_t parsed = 0;

                float angle = std::stof(possibleAngle, &parsed);

                if (parsed == possibleAngle.size())
                {
                    info.name = value.substr(0, lastSpace);
                    info.angle = angle;
                }
                else
                {
                    info.name = value;
                }
            }
            catch (...)
            {
                info.name = value;
            }
        }
        else
        {
            info.name = value;
        }

        m_collections.push_back(info);

        std::cout << "Collection: "
            << info.name
            << " Angle: "
            << info.angle
            << std::endl;
    }
}

void Model::GetCollisionGeometry(
    std::vector<physx::PxVec3>& vertices,
    std::vector<unsigned int>& indices
) const
{
    vertices.clear();
    indices.clear();

    for (const Mesh& mesh : m_meshes)
    {
        unsigned int offset =
            static_cast<unsigned int>(vertices.size());

        for (const Vertex& vertex : mesh.GetVertices())
        {
            vertices.push_back(vertex.Position);
        }

        for (unsigned int index : mesh.GetIndices())
        {
            indices.push_back(index + offset);
        }
    }
}

physx::PxTriangleMesh* Model::CreateTriangleMesh(
    physx::PxPhysics* physics,
    physx::PxCooking* cooking
) const
{
    std::vector<physx::PxVec3> vertices;
    std::vector<unsigned int> indices;

    GetCollisionGeometry(vertices, indices);

    if (vertices.empty() || indices.empty())
        return nullptr;

    if (indices.size() % 3 != 0)
        return nullptr;

    physx::PxTriangleMeshDesc meshDesc;

    meshDesc.points.count =
        static_cast<physx::PxU32>(vertices.size());

    meshDesc.points.stride = sizeof(physx::PxVec3);
    meshDesc.points.data = vertices.data();

    meshDesc.triangles.count =
        static_cast<physx::PxU32>(indices.size() / 3);

    meshDesc.triangles.stride = 3 * sizeof(unsigned int);
    meshDesc.triangles.data = indices.data();

    if (!meshDesc.isValid())
        return nullptr;

    physx::PxDefaultMemoryOutputStream writeBuffer;

    bool status = cooking->cookTriangleMesh(
        meshDesc,
        writeBuffer
    );

    if (!status)
        return nullptr;

    physx::PxDefaultMemoryInputData readBuffer(
        writeBuffer.getData(),
        writeBuffer.getSize()
    );

    return physics->createTriangleMesh(readBuffer);
}

void Model::GetGroupCollisionGeometry(
    const std::string& prefix,
    std::vector<std::vector<physx::PxVec3>>& vertices,
    std::vector<std::vector<unsigned int>>& indices
) const
{
    vertices.clear();
    indices.clear();

    std::unordered_map<std::string, size_t> groupMap;

    for (const Mesh& mesh : m_meshes)
    {
        const std::string& name = mesh.GetCodeName();

        if (name.find(prefix) != 0)
            continue;

        size_t groupIndex;

        auto it = groupMap.find(name);

        if (it == groupMap.end())
        {
            groupIndex = vertices.size();
            groupMap[name] = groupIndex;

            vertices.emplace_back();
            indices.emplace_back();
        }
        else
        {
            groupIndex = it->second;
        }

        auto& groupVertices = vertices[groupIndex];
        auto& groupIndices = indices[groupIndex];

        unsigned int offset =
            static_cast<unsigned int>(groupVertices.size());

        for (const Vertex& vertex : mesh.GetVertices())
        {
            groupVertices.push_back(vertex.Position);
        }

        for (unsigned int index : mesh.GetIndices())
        {
            groupIndices.push_back(index + offset);
        }
    }
}