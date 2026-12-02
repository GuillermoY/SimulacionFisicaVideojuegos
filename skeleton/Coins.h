#pragma once

#include "Model.h"
#include "GameObject.h"

#include <algorithm>

class Coins : public GameObject
{
public:

    explicit Coins(std::string& model) : GameObject(model, {}, 0, 1)
    {
        m_mainModel->GetGroupCollisionGeometry(
            "coin-gold",
            vertices,
            indices
        );
    }


    void update(float dt) override
    {
        m_rotation += TURN_SPEED * dt;

        if (m_rotation >= 360.0f)
            m_rotation -= 360.0f;

        m_mainModel->RotateGroupsWithPrefix(
            "coin-gold",
            m_rotation
        );
    }

    //void reset() override
    //{
    //    m_rotation = 0.0f;

    //    m_mainModel->RotateGroupsWithPrefix(
    //        "coin-gold",
    //        0.0f
    //    );
    //}

    void CreateCoinTriggers(
        physx::PxPhysics* physics,
        physx::PxScene* scene)
    {
        for (size_t i = 0; i < vertices.size(); ++i)
        {
            if (vertices[i].empty() || indices[i].empty())
                continue;

            // Calcular centro de la moneda.
            physx::PxVec3 Min(PX_MAX_F32);
            physx::PxVec3 Max(-PX_MAX_F32);

            for (const auto& vertex : vertices[i])
            {
                Min.x = std::min(Min.x, vertex.x);
                Min.y = std::min(Min.y, vertex.y);
                Min.z = std::min(Min.z, vertex.z);

                Max.x = max(Max.x, vertex.x);
                Max.y = max(Max.y, vertex.y);
                Max.z = max(Max.z, vertex.z);
            }

            physx::PxVec3 center = (Min + Max) * 0.5f;

            physx::PxVec3 dimensions = (Max - Min) * 0.5f;

            // Crear un trigger esférico.
            float radius = dimensions.magnitude();

            physx::PxTransform pose(
                m_Transform.p + m_Transform.q.rotate(center * m_scale),
                m_Transform.q
            );

            physx::PxRigidStatic* actor =
                physics->createRigidStatic(pose);

            if (!actor)
                continue;

            physx::PxMaterial* material =
                physics->createMaterial(0, 0, 0);

            physx::PxShape* shape =
                physics->createShape(
                    physx::PxSphereGeometry(radius * m_scale),
                    *material
                );

            shape->setFlag(
                physx::PxShapeFlag::eSIMULATION_SHAPE,
                false
            );

            shape->setFlag(
                physx::PxShapeFlag::eTRIGGER_SHAPE,
                true
            );

            actor->attachShape(*shape);

            scene->addActor(*actor);

            coinActors.push_back(actor);

            shape->release();
            material->release();
        }
    }

    void setPos(physx::PxVec3 position) override
    {
        GameObject::setPos(position);

        for (size_t i = 0; i < coinActors.size(); ++i)
        {
            physx::PxTransform pose;

            pose.p = m_Transform.p +
                m_Transform.q.rotate(coinOffsets[i]);

            pose.q = m_Transform.q;

            coinActors[i]->setGlobalPose(pose);
        }
    }

    void reset() override
    {
        GameObject::reset();

        setPos(m_Transform.p);

        m_rotation = 0.0f;

        m_mainModel->RotateGroupsWithPrefix(
            "coin-gold",
            0.0f
        );
    }

private:
    std::vector<std::vector<physx::PxVec3>> vertices;
    std::vector<std::vector<unsigned int>> indices;
    std::vector<physx::PxRigidStatic*> coinActors;
    std::vector<physx::PxVec3> coinOffsets;

    float m_rotation = 0.0f;
    const float TURN_SPEED = 180.0f;
};

/*Al crear trigger
coinOffsets.push_back(center * m_scale);
*/