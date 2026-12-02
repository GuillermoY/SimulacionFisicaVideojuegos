#pragma once

#include "RenderUtils.hpp"
#include "Vector3D.h"

#include "Model.h"
#include "GameObject.h"
#include "ForceGenerator.h"
#include "SpringPhysxFG.h"
#include "ParticleSystem.h"
#include "People.h"
#include <string>
#include <iostream>
using namespace std;
class Player
{
public:

    explicit Player(std::string model, Vector3D pos, float rotY, float scale,
        physx::PxPhysics* physics, physx::PxScene* scene);
    ~Player();

    void update(float dt);
    void syncTransforms();
    void checkPressedInputs(unsigned char key);
    void checkSpecialPressedInputs(int key);
    void checkUpInputs(unsigned char key);
    void checkSpecialUpInputs(int key);

    float getSpeed() { return currSpeed; };
    
    physx::PxTransform getTransform() { return leader->getTransform(); };
private:
    void move(float dt);
    void jump(float dt);
    bool isGrounded();
    bool isJumping = true;
    float currJump = 0;
    int nJumps = 2;

    People* leader;
    vector<People*> followers;
    vector<ForceGenerator*> generadores;
    vector<ParticleSystem*> sistemas;
    vector<SpringPhysxFG*> springs;
    physx::PxPhysics* _physics = nullptr;
    physx::PxScene* _scene = nullptr;


    //physx::PxTransform m_Transform;
    float m_Yrotation;

    bool keys[256] = {false};
    bool specialKeys[256] = { false };


    const float RUN_SPEED = 8;
    const float MAX_SPEED = 30;
    const float TURN_SPEED = 3;
    const float JUMP_SPEED = 450.f;
    const float JUMP_LIMIT = 5.0f;
    const float TIMETOMAX_SPEED = 30000;
    static constexpr int  START_FOLLOWERS = 5;

    float currtime = 0;
    float currSpeed = RUN_SPEED;
    float speedIncrease = 0.000003;
    float currTurnSpeed = 0;

    float maxRot = 0.4f;
    float maxForce = 50.0f; // Fuerza máxima para borrar el necesario
};