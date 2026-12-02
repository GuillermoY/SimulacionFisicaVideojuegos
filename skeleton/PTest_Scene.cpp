#include "PTest_Scene.h"
#include <string>
void PTest_Scene::init()
{
    cam = GetCamera();
    if (cam)
        cam->setMove(DEBUG);

    physx::PxSceneDesc sceneDesc(
        _physics->getTolerancesScale()
    );

    sceneDesc.gravity = physx::PxVec3(0, -9.81f, 0);

    sceneDesc.filterShader = CustomFilterShader;

    sceneDesc.simulationEventCallback = collisionCallback;

    m_button = new Button(
        Snippets::loadTexture("Assets/aceOfHearts.png"),
        glutGet(GLUT_WINDOW_WIDTH) - 100 - 20, 5, 100, 100,
        []() { std::cout << "¡Botón pulsado!" << std::endl; }
    );

    player = new Player(std::string("Models/Charact.obj"), { 0,20,-10 }, 0, 0.5f, _physics, _scene);
    layout = new LayoutGenerator(player, _physics, _cooking, _scene, _foundation);


    Snippets::initCustomFont("Fonts/GFSDidot.ttf", 24.0f);
    m_testTexture = Snippets::loadTexture("Assets/aceOfHearts.png");
}

void PTest_Scene::render()
{
    Snippets::drawCustomText("Hola me llamo Guille", 20.0f, 40.0f, {1,0,1});
    Snippets::drawImage(m_testTexture, glutGet(GLUT_WINDOW_WIDTH) - 100 - 20, 5, 100, 100);

    m_button->render();
}

void PTest_Scene::update(double dt)
{
    player->update(dt);
    auto p = player->getTransform().p;

    _scene->simulate(dt);
    _scene->fetchResults(true);

    if (!DEBUG)
        cam->setTransform(player->getTransform(), 5.0f, 4.0f, dt);

    player->syncTransforms();

    layout->update(dt);
}

void PTest_Scene::keyPress(unsigned char key, const physx::PxTransform& camera)
{
    //std::cout << "Tecla recibida: " << key << std::endl;
    if (key == '.')
        changeDebug();

    player->checkPressedInputs(key);
}
void PTest_Scene::specialKeyPress(int key, const physx::PxTransform& camera)
{
    //std::cout << "Tecla recibida: " << key << std::endl;
    player->checkSpecialPressedInputs(key);
}

void PTest_Scene::keyUp(unsigned char key, const physx::PxTransform& camera)
{
    player->checkUpInputs(key);
}

void PTest_Scene::specialKeyUp(int key, const physx::PxTransform& camera)
{
    player->checkSpecialUpInputs(key);
}

void PTest_Scene::handleMouseCallback(float x, float y)
{
    m_button->mouseCallback(x, y);
}

void PTest_Scene::handleMouseHover(float x, float y)
{
    m_button->mouseInside(x, y);
}

void PTest_Scene::addPhysics(PxPhysics* physics, PxScene* scene, physx::PxCooking* cooking, physx::PxFoundation* foundation)
{
    _physics = physics;
    _scene = scene;
    _foundation = foundation;
    _cooking = cooking;
    _sistema = new SistemaSolidoRigido(physics, dynamic_cast<PxScene*>(this));
    _scene->setGravity(physx::PxVec3(0.0f, -9.81f, 0.0f));
}


void PTest_Scene::cleanup()
{
    if (GetCamera())
        GetCamera()->setMove(true);

    delete m_testModel; m_testModel = nullptr;
    delete m_modelRenderItem; m_modelRenderItem = nullptr;
    delete layout; layout = nullptr;
    delete player; player = nullptr;
    delete _sistema; _sistema = nullptr;
    delete m_button; m_button = nullptr;
}

/*
CALLBACKS
GameCollisionCallback* collisionCallback =
    new GameCollisionCallback();

sceneDesc.simulationEventCallback = collisionCallback;


Y cuando crees la escena, configura:


cpp
physx::PxSceneDesc sceneDesc(
    _physics->getTolerancesScale()
);

sceneDesc.gravity = physx::PxVec3(0, -9.81f, 0);

sceneDesc.filterShader = CustomFilterShader;

sceneDesc.simulationEventCallback = collisionCallback;
Después creas la escena normalmente:


cpp
_scene = _physics->createScene(sceneDesc);
3. Importante
Para que onTrigger() funcione, debes haber configurado también:


cpp
sceneDesc.simulationEventCallback = collisionCallback;
Y en las monedas:


cpp
shape->setFlag(
    physx::PxShapeFlag::eSIMULATION_SHAPE,
    false
);

shape->setFlag(
    physx::PxShapeFlag::eTRIGGER_SHAPE,
    true
);
Con esto tendrás detección de monedas sin que el jugador rebote al tocarlas.
*/