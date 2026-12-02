#pragma once

#include "LayoutGenerator.h"
#include "GameObject.h"
#include "Coins.h"
#include "Cars.h"
using namespace std;

class Tile : public GameObject
{
public:

    struct tileModel
    {
        string modelPath;

        vector<string> objectPaths;

        float scale = 1.0f;
    };

    Tile(tileModel& model, physx::PxVec3 position, float scale)
        : GameObject(model.modelPath, position, -90, scale)
    { 
        for (const std::string& path : model.objectPaths)
        {
            // Crear objetos secundarios.
            objects.push_back(new GameObject(path, position, -90, scale));
        }
    }

    void update(float dt) override
    {
        for (GameObject* obj : objects)
        {
            // Crear objetos secundarios.
            obj->update(dt);
        }
    }

    void reset() override
    {
        GameObject::reset();

        for (GameObject* obj : objects)
        {
            // Crear objetos secundarios.
            obj->reset();
        }
    }


    physx::PxTriangleMesh* CreateCollisionMesh(
        physx::PxPhysics* physics,
        physx::PxCooking* cooking
    ) const
    {
        std::vector<physx::PxVec3> vertices;
        std::vector<unsigned int> indices;

        GetCollisionGeometry(vertices, indices);

        if (vertices.empty() || indices.empty())
            return nullptr;

        physx::PxTriangleMeshDesc desc;

        desc.points.count =
            static_cast<physx::PxU32>(vertices.size());

        desc.points.stride = sizeof(physx::PxVec3);
        desc.points.data = vertices.data();

        desc.triangles.count =
            static_cast<physx::PxU32>(indices.size() / 3);

        desc.triangles.stride = sizeof(unsigned int) * 3;
        desc.triangles.data = indices.data();

        if (!desc.isValid())
            return nullptr;

        physx::PxDefaultMemoryOutputStream writeBuffer;

        if (!cooking->cookTriangleMesh(desc, writeBuffer))
            return nullptr;

        physx::PxDefaultMemoryInputData readBuffer(
            writeBuffer.getData(),
            writeBuffer.getSize()
        );

        return physics->createTriangleMesh(readBuffer);
    }

    void GetCollisionGeometry(
        std::vector<physx::PxVec3>& vertices,
        std::vector<unsigned int>& indices
    ) const
    {
        GameObject::GetCollisionGeometry(vertices, indices);

        for (GameObject* obj : objects)
        {
            if (!obj)
                continue;

            std::vector<physx::PxVec3> objVertices;
            std::vector<unsigned int> objIndices;

            obj->GetCollisionGeometry(objVertices, objIndices);

            unsigned int offset =
                static_cast<unsigned int>(vertices.size());

            vertices.insert(
                vertices.end(),
                objVertices.begin(),
                objVertices.end()
            );

            for (unsigned int index : objIndices)
                indices.push_back(index + offset);
        }
    }
    ~Tile()
    {

        for (GameObject* obj : objects)
        {
            delete obj;
        }

        objects.clear();
    }
private:
    vector<GameObject*> objects;
};