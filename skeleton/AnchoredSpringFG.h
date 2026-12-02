#pragma once
#include "SpringForceGenerator.h"
#include "core.hpp"

using namespace std;

class AnchoredSpringFG : public SpringForceGenerator
{
public:
	AnchoredSpringFG(double k, double r, double resting, const Vector3D& anchor_pos, bool visibleAnchor = true) :
		SpringForceGenerator(k, r, resting, nullptr) {
		
		_other = new Particle(anchor_pos, { 0,0,0 }, 1e6, { 0,0,0 },
			{ 1.0f,1.0f,1.0f,1.0f }, physx::PxBoxGeometry(2.0f, 2.0f, 2.0f), visibleAnchor);
		_other->changeDeletability(false);
	}

	void setPos(const Vector3D& pos)
	{
		_other->setPos(pos);
	}

	PxVec3 getPos()
	{
		return _other->getPos();
	}

	virtual ~AnchoredSpringFG() { delete _other; };
	
};