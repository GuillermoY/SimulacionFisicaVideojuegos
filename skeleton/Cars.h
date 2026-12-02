#pragma once

#include "Model.h"
#include <vector>

class Cars
{
public:

    explicit Cars(Model* model)
        : m_model(model)
    {
        if (!m_model)
            return;

        for (const Model::CarInfo& info : m_model->GetCarsInfo())
        {
            CarData car;

            car.prefix = info.prefix;

            car.position = physx::PxVec3(0.0f);
            car.iniPos = physx::PxVec3(0.0f);


            car.angle = info.angle;
            car.direction = info.direction;

            if (car.direction.magnitudeSquared() > 0.0001f)
                car.direction.normalize();

            m_model->RotateGroupsWithPrefix(
                car.prefix,
                car.angle
            );

            indv_cars.push_back(car);
        }
    }
    void update(float dt)
    {
        for (CarData& car : indv_cars)
        {
            car.position += car.direction * car.m_speed * dt;

            m_model->MoveGroupsWithPrefix(
                car.prefix,
                car.position
            );
        }
    }

    void reset()
    {
        for (CarData& car : indv_cars)
        {
            car.position = car.iniPos;

            m_model->MoveGroupsWithPrefix(
                car.prefix,
                car.position
            );
        }
    }
private:

    struct CarData
    {
        std::string prefix;
        physx::PxVec3 position = physx::PxVec3(0.0f);
        physx::PxVec3 iniPos = physx::PxVec3(0.0f);
        physx::PxVec3 direction = physx::PxVec3(0, 0, 1);

        float angle=0;

        float m_speed = 2.0f;
    };

    Model* m_model;
    std::vector<CarData> indv_cars;
};