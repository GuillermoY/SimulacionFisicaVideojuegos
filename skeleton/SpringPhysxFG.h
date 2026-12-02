#pragma once
#include "Particle.h"
#include "ForceGenerator.h"
#include "core.hpp"

using namespace std;
class SpringPhysxFG
{
public:
    SpringPhysxFG(
        float k,
        float r,
        float resting_length,
        physx::PxRigidDynamic* a,
        physx::PxRigidDynamic* b
    )
        : _k(k),
        _r(r),
        _resting_length(resting_length),
        aBody(a),
        bBody(b)
    {
    }

    float getActualForce()
    {
        return actualForce;
    }

    void applyForce()
    {
        if (!aBody || !bBody)
            return;

        physx::PxVec3 relative_pos_vector = bBody->getGlobalPose().p - aBody->getGlobalPose().p;

        float length = relative_pos_vector.normalize();

        float delta_x = length - _resting_length;
        
        if (length < minLength)
            return;

        physx::PxVec3 force = relative_pos_vector * delta_x * _k;

        physx::PxVec3 sumVel = bBody->getLinearVelocity() - aBody->getLinearVelocity();

        physx::PxVec3 forceRoz = sumVel * _r;

        physx::PxVec3 totalForce = forceRoz + force;

        float maxForce = 50.0f;
        actualForce = totalForce.magnitude();
        if (actualForce > maxForce)
        {
            totalForce = totalForce.getNormalized() * maxForce;
        }


        bBody->addForce(-totalForce);
    }

private:
    float _k;
    float _r;
    float _resting_length;
    float actualForce;
    float minLength = 0.0001f;

    physx::PxRigidDynamic* aBody;
    physx::PxRigidDynamic* bBody;
};