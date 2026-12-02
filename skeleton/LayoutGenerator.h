#pragma once

#include "PxPhysicsAPI.h"
#include "Scene.h"
#include "RenderUtils.hpp"
#include "Model.h"
#include "Player.h"
#include "Tile.h"

#include <iostream>
#include <algorithm>
#include <vector>
#include <deque>
#include <array>
#include <random>
#include <unordered_map>

using namespace std;

class LayoutGenerator
{
public:

	LayoutGenerator(Player* player, physx::PxPhysics* physics, physx::PxCooking* cooking, PxScene* scene, physx::PxFoundation* foundation);
	~LayoutGenerator();

	void update(double dt);
	void addTileType(Tile::tileModel);
private:

	void spawnTile(int tileIndex);
	void recycleTile();

	physx::PxTriangleMesh* GetTriangleMesh(const std::string& path);
	physx::PxTriangleMesh* LayoutGenerator::CreateTriangleMeshCollider(const std::string& modelPath);

	float zSpawn = -10;
	float delTileTime = 3;
	float tileLength = 30.0f;
	float spawnMargin = 40.0f;
	float deleteMargin = -15.0f;
	float tileSize = 5.0f;

	int nMaxActiveTiles = 5;
	vector <Tile::tileModel > totalTiles;
	deque<Tile*> activeTiles;

	int currTiles = 0;

	Player* _player = nullptr;
	
	physx::PxPhysics* _physics = nullptr;
	PxScene* _scene = nullptr;

	physx::PxCooking* _cooking;
	physx::PxFoundation* _foundation;
	std::deque<physx::PxRigidStatic*> activeActors;
	std::vector<physx::PxTriangleMesh*> collisionMeshes;

	std::unordered_map<std::string, physx::PxTriangleMesh*> collisionCache;
};