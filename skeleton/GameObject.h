#pragma once

#include "RenderUtils.hpp"
#include "Vector3D.h"

#include "Model.h"
#include <string>
#include <iostream>
class GameObject
{
public:

    GameObject(std::string model, Vector3D pos, float rotY, float scale) {
        m_mainModel = new Model();
        m_mainModel->Load(model);
        m_Yrotation = rotY;
        m_startYrotation = m_Yrotation;
        float radianes = rotY * (PxPi / 180.0f);
        physx::PxQuat rotacion(radianes, physx::PxVec3(0.0f, 1.0f, 0.0f));
        physx::PxVec3 posicion(pos.x,pos.y,pos.z);
        m_Transform = physx::PxTransform(posicion,rotacion);

        m_startTransform = m_Transform;
        m_scale = scale;    
        m_renderItem = new ModelRenderItem(
            m_mainModel,
            &m_Transform,
            physx::PxVec3(scale)
        );
    }
    virtual ~GameObject() {
        if (m_staticPhysicsActor)
        {
            m_staticPhysicsActor->getScene()->removeActor(*m_staticPhysicsActor);
            m_staticPhysicsActor->release();
            m_staticPhysicsActor = nullptr;
        }
        if (m_dynamicPhysicsActor)
        {
            m_dynamicPhysicsActor->getScene()->removeActor(*m_dynamicPhysicsActor);
            m_dynamicPhysicsActor->release();
            m_dynamicPhysicsActor = nullptr;
        }

        delete m_renderItem;
        m_renderItem = nullptr;

        delete m_mainModel;
        m_mainModel = nullptr;
    };

    virtual void update(float dt) {};

    physx::PxTransform getTransform() { return m_Transform; };
    void setTransform(physx::PxTransform transform) { m_Transform = transform; };

    virtual void setPos(physx::PxVec3 transform) { m_Transform.p = transform;
    if (m_staticPhysicsActor)
        m_staticPhysicsActor->setGlobalPose(m_Transform);
    if (m_dynamicPhysicsActor)
        m_dynamicPhysicsActor->setGlobalPose(m_Transform);
    };
    physx::PxVec3 getPos() { return m_Transform.p; };

    void SetStaticPhysicsActor(physx::PxRigidStatic* actor) { m_staticPhysicsActor = actor; }
    void SetDynamicPhysicsActor(physx::PxRigidDynamic* actor) { m_dynamicPhysicsActor = actor; }

    physx::PxRigidStatic* GetStaticPhysicsActor() const { return m_staticPhysicsActor; }
    physx::PxRigidDynamic* GetDynamicPhysicsActor() const { return m_dynamicPhysicsActor; }

    virtual void reset()
    {
        m_Transform = m_startTransform;
        m_Yrotation = m_startYrotation;
        if (m_staticPhysicsActor)
            m_staticPhysicsActor->setGlobalPose(m_Transform);
        if (m_dynamicPhysicsActor)
            m_dynamicPhysicsActor->setGlobalPose(m_Transform);
    }


    Model* getModel() const
    {
        return m_mainModel;
    }

    float getScale() const
    {
        return m_scale;
    }

    void GetCollisionGeometry(
        std::vector<physx::PxVec3>& vertices,
        std::vector<unsigned int>& indices
    ) const
    {
        vertices.clear();
        indices.clear();

        if (!m_mainModel)
            return;

        m_mainModel->GetCollisionGeometry(vertices, indices);

        physx::PxQuat rotation = m_Transform.q;

        for (physx::PxVec3& vertex : vertices)
        {
            vertex *= m_scale;
            //vertex = rotation.rotate(vertex);
        }
    }

    void createDynamicPhysics(
        physx::PxPhysics* physics,
        physx::PxScene* scene,
        float mass)
    {
        PxRigidDynamic* playerActor =
            physics->createRigidDynamic(m_Transform);
        playerActor->setRigidDynamicLockFlags(
            physx::PxRigidDynamicLockFlag::eLOCK_ANGULAR_X |
            physx::PxRigidDynamicLockFlag::eLOCK_ANGULAR_Y |
            physx::PxRigidDynamicLockFlag::eLOCK_ANGULAR_Z 
        );
        physx::PxMaterial* material =
            physics->createMaterial(0.5f, 0.5f, 0.0f);        
        physx::PxShape* shape =
            physics->createShape(
                physx::PxCapsuleGeometry(0.2f, 0.5f),
                *material
            );
        playerActor->setMaxLinearVelocity(15.0f);

        playerActor->attachShape(*shape);
        SetDynamicPhysicsActor(playerActor);
        shape->release();
        physx::PxRigidBodyExt::updateMassAndInertia(*playerActor, mass);

        m_dynamicPhysicsActor->setRigidBodyFlag(
            physx::PxRigidBodyFlag::eENABLE_CCD,
            true
        );
        scene->addActor(*playerActor);
    }

protected:

    physx::PxTransform m_Transform;
    physx::PxTransform m_startTransform;
    float m_Yrotation;
    float m_scale;
    float m_startYrotation;
    Model* m_mainModel;
    ModelRenderItem* m_renderItem = nullptr;

    physx::PxRigidStatic* m_staticPhysicsActor = nullptr;
    physx::PxRigidDynamic* m_dynamicPhysicsActor = nullptr;
};