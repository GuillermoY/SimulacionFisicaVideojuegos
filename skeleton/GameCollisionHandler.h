#pragma once

#include "PxPhysicsAPI.h"
#include <iostream>

class GameCollisionCallback :
    public physx::PxSimulationEventCallback
{
public:

    void onTrigger(
        physx::PxTriggerPair* pairs,
        physx::PxU32 count
    ) override
    {
        //for (physx::PxU32 i = 0; i < count; i++)
        //{
        //    auto* coin = static_cast<Coins*>(
        //        pairs[i].triggerActor->userData
        //        );

        //    if (coin &&
        //        (pairs[i].status &
        //            physx::PxPairFlag::eNOTIFY_TOUCH_FOUND))
        //    {
        //        coin->collect();
        //    }
        //}
        
    }

    void onConstraintBreak(
        physx::PxConstraintInfo*, physx::PxU32) override {
    }

    void onWake(
        physx::PxActor**, physx::PxU32) override {
    }

    void onSleep(
        physx::PxActor**, physx::PxU32) override {
    }

    void onContact(
        const physx::PxContactPairHeader&,
        const physx::PxContactPair*,
        physx::PxU32) override {
    }

    void onAdvance(
        const physx::PxRigidBody* const*,
        const physx::PxTransform*,
        const physx::PxU32) override {
    }
};