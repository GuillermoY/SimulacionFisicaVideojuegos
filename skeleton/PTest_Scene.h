#pragma once

#include "PxPhysicsAPI.h"
#include "Scene.h"
#include "RenderUtils.hpp"
#include "Model.h"
#include "Player.h"
#include "GameObject.h"
#include "LayoutGenerator.h"
#include "Button.h"
#include "Practica5/SistemaSolidoRigido.h"
#include "Practica5/SolidoRigido.h"
#include "PhysicsFilters.h"
#include "GameCollisionHandler.h"

#include <iostream>
#include <algorithm>
#include <vector>
#include <array>
#include <utility>

class PTest_Scene : public Scene
{
public:

    explicit PTest_Scene(std::string name): Scene(std::move(name)) {
        _physics = nullptr;
        _scene = nullptr;
        _sistema = nullptr;
    }

    void init() override;
    void update(double dt) override;
    void keyPress(unsigned char key, const physx::PxTransform& camera) override;
    void specialKeyPress(int key, const physx::PxTransform& camera) override;
    void keyUp(unsigned char key, const physx::PxTransform& camera) override;
    void specialKeyUp(int key, const physx::PxTransform& camera) override;
    void handleMouseCallback(float x, float y) override;
    void handleMouseHover(float x, float y) override;
    void addPhysics(physx::PxPhysics* physics, physx::PxScene* scene, physx::PxCooking* cooking, physx::PxFoundation* foundation) override;

    void cleanup() override;
    void render() override;

private:
    void DrawPlayerHitbox(physx::PxRigidDynamic* actor);
    void changeDebug() { DEBUG = !DEBUG; };

    physx::PxPhysics* _physics = nullptr;
    physx::PxCooking* _cooking = nullptr;
    physx::PxScene* _scene = nullptr;

    SistemaSolidoRigido* _sistema;

    float m_targetRotation = 0.0f;
    float m_currentRotation = 0.0f;

    float m_rotationSpeed = 5.0f;
    float m_maxRotation = 15.0f;

    bool DEBUG = false;

    Model* m_testModel = nullptr;
    ModelRenderItem* m_modelRenderItem = nullptr;
    physx::PxTransform m_modelTransform;

    Model* m_playerModel = nullptr;
    Player* player;
    physx::PxFoundation* _foundation = nullptr;

    Camera* cam;

    LayoutGenerator* layout;

    GLuint m_testTexture;

    Button* m_button;

    GameCollisionCallback* collisionCallback = nullptr;
};