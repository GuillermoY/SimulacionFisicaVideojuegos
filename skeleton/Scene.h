#pragma once

#include <string>
#include "PxPhysicsAPI.h"
#include "Render/Camera.h"

// Clase base para las distintas escenas de la aplicación.
// Provee la interfaz mínima que debe implementar cualquier escena:
// inicialización, limpieza, actualización por frame y manejo de teclado.
class Scene {
public:
    // Construye la escena con un nombre identificador.
    explicit Scene(std::string name) : m_name(std::move(name)) {}
    virtual ~Scene() = default;

    // Inicializa recursos de la escena (físicos, gráficos, datos, ...).
    virtual void init() = 0;

    // Libera los recursos asignados en init().
    virtual void cleanup() = 0;

    // Actualiza la lógica de la escena.
    // dt: tiempo en segundos transcurrido desde la última actualización.
    virtual void update(double dt) = 0;

    // Manejo de pulsación de tecla.
    // Se recibe la tecla pulsada y la transformada de la cámara para
    // permitir respuestas dependientes de la orientación/posición de la cámara.
    // Método opcional que puede ser sobrescrito por escenas que lo necesiten.
    virtual void keyPress(unsigned char key, const physx::PxTransform& cameraTransform) {}
    virtual void specialKeyPress(int key, const physx::PxTransform& cameraTransform) {}

    // Manejo de liberación de tecla.
    // Se recibe la tecla levantada y la transformada de la cámara para
    // permitir respuestas dependientes de la orientación/posición de la cámara.
    // Método opcional que puede ser sobrescrito por escenas que lo necesiten.
    virtual void keyUp(unsigned char key, const physx::PxTransform& cameraTransform) {}
    virtual void specialKeyUp(int key, const physx::PxTransform& cameraTransform) {}

    virtual void handleMouseCallback(float x, float y) {};
    virtual void handleMouseHover(float x, float y) {};
    virtual void addPhysics(physx::PxPhysics* physics, physx::PxScene* scene, physx::PxCooking* cooking, physx::PxFoundation* foundation) {};

    // Devuelve el nombre identificador de la escena.
    [[nodiscard]] const std::string& getName() const { return m_name; }


    virtual void render() {};

protected:
    // Nombre de la escena (útil para identificarla en menús o logs).
    std::string m_name;
};