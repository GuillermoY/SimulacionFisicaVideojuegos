
#pragma once
#ifndef MESH_H
#define MESH_H

#include <vector>
#include "PxPhysicsAPI.h"
#include "Texture.h"

struct Vertex
{
    physx::PxVec3 Position;
    physx::PxVec3 Normal;
    physx::PxVec2 TexCoords;
};

class Mesh
{
public:
    Mesh(
        std::string m_codeName,
        const std::vector<Vertex>& vertices,
        const std::vector<unsigned int>& indices,
        Texture* texture,
        const physx::PxVec3& color
    );

    const std::string& GetCodeName() const
    {
        return m_codeName;
    }

    void SetGroupRotation(float degrees)
    {
        m_groupTransform.q = physx::PxQuat(
            degrees * physx::PxPi / 180.0f,
            physx::PxVec3(0, 1, 0)
        );
    }

    void SetInitialTransform(const physx::PxTransform& transform)
    {
        m_initialTransform = transform;
    }

    void SetGroupPosition(const physx::PxVec3& position)
    {
        m_groupTransform.p = position;
    }

    void SetGroupRotation(const physx::PxQuat& rotation)
    {
        m_groupTransform.q = rotation;
    }

    const std::vector<Vertex>& GetVertices() const
    {
        return m_vertices;
    }

    const std::vector<unsigned int>& GetIndices() const
    {
        return m_indices;
    }

    void Draw() const;

private:
    std::vector<Vertex> m_vertices;
    std::vector<unsigned int> m_indices;

    Texture* m_texture;
    physx::PxVec3 m_color;
    std::string m_codeName;


    physx::PxTransform m_initialTransform;
    physx::PxTransform m_groupTransform = physx::PxTransform(physx::PxIdentity);
    physx::PxVec3 m_pivot;
};

#endif
