#pragma once

#include "Model.h"
#include "GameObject.h"
#include "PArticle.h"

#include <algorithm>

class People : public GameObject
{
private:
    float responsiveness = 1;
public:
    explicit People(std::string model, Vector3D pos, float rotY, float scale, 
        physx::PxPhysics* physics, physx::PxScene* scene) :
        GameObject(model, pos, rotY, scale) {
        createDynamicPhysics(physics, scene, 5.0f);

        m_Transform = m_dynamicPhysicsActor->getGlobalPose();

        m_Transform.q = physx::PxQuat(
            m_Yrotation - 95 * physx::PxPi / 180.0f,
            physx::PxVec3(0, 1, 0)
        );

        m_dynamicPhysicsActor->setGlobalPose(m_Transform);
    };

    void update(float m_Yrotation, float currSpeed, float currTurnSpeed)
    {
        if (!m_dynamicPhysicsActor)
            return;

        m_Transform = m_dynamicPhysicsActor->getGlobalPose();

        m_Transform.p.x += currTurnSpeed;
        m_Transform.p.z += currSpeed;

        //auto vel = m_dynamicPhysicsActor->getLinearVelocity();
        //m_dynamicPhysicsActor->setLinearVelocity(
        //    physx::PxVec3(vel.x, vel.y, currSpeed + vel.z)
        //);

        m_Transform.q = physx::PxQuat(
            m_Yrotation - 95 * physx::PxPi / 180.0f,
            physx::PxVec3(0, 1, 0)
        );

        m_dynamicPhysicsActor->setGlobalPose(m_Transform);
    }

    void syncTransforms()
    {
        m_Transform = m_dynamicPhysicsActor->getGlobalPose();
        m_dynamicPhysicsActor->setGlobalPose(m_Transform);
    }
};