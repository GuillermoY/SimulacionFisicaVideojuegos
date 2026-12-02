#include "Player.h"
#include <cmath>

using namespace std;

Player::Player(std::string model, Vector3D pos, float rotY, float scale, 
    physx::PxPhysics* physics, physx::PxScene* scene) : m_Yrotation(rotY), _physics(physics), _scene(scene)
{
    leader = new People(model, pos, rotY, scale, _physics, _scene);

    // Ángulo áureo en radianes: pi * (3 - sqrt(5))
    const double anguloAureo = PxPi * (3.0 - std::sqrt(5.0));
    const float spacing = 0.6f;

    for (int i = 0; i < START_FOLLOWERS; ++i)
    {
        float r = spacing * std::sqrt(float(i + 1));
        float theta = i * anguloAureo;

        float x = pos.x + std::cos(theta) * r;
        float z = pos.z + std::sin(theta) * r;

        Vector3D followerPos = { x, pos.y, z };

        followers.push_back(
            new People(model, followerPos, rotY, scale, _physics, _scene)
        );
        springs.push_back(
            new SpringPhysxFG(
                15.0f,
                8.0f,
                r,
                leader->GetDynamicPhysicsActor(),
                followers[i]->GetDynamicPhysicsActor()
            )
        );
        //if (i > 0)
        //    springs.push_back(
        //        new SpringPhysxFG(
        //            15.0f,
        //            8.0f,
        //            r,
        //            followers[i-1]->GetDynamicPhysicsActor(),
        //            followers[i]->GetDynamicPhysicsActor()
        //        )
        //);
    }
}

void Player::update(float dt)
{
    move(dt);
    currtime += dt;
}
void Player::move(float dt)
{
    currTurnSpeed = 0;
    isJumping = false;
    if (keys['a'] || keys['A'] ||
        specialKeys[GLUT_KEY_LEFT])
    {
        currTurnSpeed = TURN_SPEED;
    }
    if (keys['d'] || keys['D'] ||
        specialKeys[GLUT_KEY_RIGHT])
    {
        currTurnSpeed = -TURN_SPEED;
    }
    if (keys['w'] || keys['W'] || keys[' '] ||
        specialKeys[GLUT_KEY_UP])
    {
        jump(dt);
    }

    if (currTurnSpeed != 0)
    {
        m_Yrotation += currTurnSpeed * dt;
    }
    else
    {
        m_Yrotation += (m_Yrotation / 2) * -TURN_SPEED * dt;
    }
    if (m_Yrotation > maxRot)
        m_Yrotation = maxRot;
    if (m_Yrotation < -maxRot)
        m_Yrotation = -maxRot;


    // Desplazamiento
    if (currtime < TIMETOMAX_SPEED)
        currSpeed += speedIncrease;

    // Mismo desplazamiento para todos
    leader->update(m_Yrotation, currSpeed * dt, currTurnSpeed * TURN_SPEED * dt);
    for (People* follower : followers)
    {
        follower->update(m_Yrotation, currSpeed * dt, currTurnSpeed * TURN_SPEED * dt);
    }
    for (SpringPhysxFG* spring : springs)
    {
        spring->applyForce();

        //if (spring->getActualForce() > maxForce)
        //{
        //    delete spring;
        //}
    }
}
void Player::jump(float dt)
{
    if (isGrounded() && currJump < JUMP_LIMIT)
    {
        currJump += dt;
        leader->GetDynamicPhysicsActor()->addForce(physx::PxVec3(0, JUMP_SPEED, 0), physx::PxForceMode::eFORCE);
        for (People* follower : followers)
        {
            follower->GetDynamicPhysicsActor()->addForce(physx::PxVec3(0, JUMP_SPEED, 0), physx::PxForceMode::eFORCE);
        }
    }
    else
    {
        isJumping = false;
        currJump = 0;
    }
}

bool Player::isGrounded()
{
    auto actor = leader->GetDynamicPhysicsActor();

    physx::PxVec3 pos = actor->getGlobalPose().p;

    // Empezamos cerca de los pies de la cápsula.
    physx::PxVec3 origin = pos + physx::PxVec3(0, -0.10f, 0);

    physx::PxVec3 direction(0, -1, 0);

    physx::PxRaycastBuffer hit;

    physx::PxQueryFilterData filterData;
    filterData.flags = physx::PxQueryFlag::eSTATIC;

    // Si se choca con un objeto estático a los pies del jugador se envia true
    return _scene->raycast(
        origin,
        direction,
        0.3f,
        hit,
        physx::PxHitFlag::eDEFAULT,
        filterData
    );

}
void Player::checkPressedInputs(unsigned char key)
{
    keys[key] = true;
}

void Player::checkUpInputs(unsigned char key)
{
    keys[key] = false;
}


void Player::checkSpecialPressedInputs(int key)
{
    specialKeys[key] = true;
}

void Player::checkSpecialUpInputs(int key)
{
    specialKeys[key] = false;
}

void Player::syncTransforms()
{
    leader->syncTransforms();
    for (People* follower : followers)
    {
        follower->syncTransforms();
        //follower->update(m_Yrotation, currSpeed * dt, currTurnSpeed * TURN_SPEED * dt);
    }
}

Player::~Player()
{
    for (People* follower : followers)
    {
        if (follower)
            delete follower;
    }
    followers.clear();
    for (SpringPhysxFG* spring : springs)
    {
        delete spring;
    }
    springs.clear();
    delete leader; leader = nullptr;
    for (ForceGenerator* generador : generadores)
    {
        delete generador;
    }
    generadores.clear();
}