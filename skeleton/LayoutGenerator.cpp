#include "LayoutGenerator.h"

LayoutGenerator::LayoutGenerator(Player* player, physx::PxPhysics* physics, physx::PxCooking* cooking, PxScene* scene, physx::PxFoundation* foundation) :
	_player(player), _physics(physics), _scene(scene), _foundation(foundation), _cooking(cooking)
{
	addTileType({ "Models/Tile1/Road.obj" ,
        {
        {"Models/Tile1/Coins.obj"},
        {"Models/Tile1/Obstacle.obj"}}
        });
	addTileType({ "Models/TestTile2.obj" });
	addTileType({ "Models/Tile3/Road.obj",
		{
		{"Models/Tile3/CarL.obj"},
		{"Models/Tile3/CarR.obj"},
		{"Models/Tile3/People.obj"}} });
	for (int i = 1; i <= nMaxActiveTiles; ++i)
	{
		spawnTile(rand() % totalTiles.size()); // entre 0 y nMaxActiveTiles-1		
	}
}

void LayoutGenerator::update(double dt)
{
	for (GameObject* tile : activeTiles)
	{
		if (tile)
			tile->update(dt);
	}

	if ((_player->getTransform().p.z + spawnMargin) > zSpawn - (tileLength))
	{
		while (activeTiles.size() < nMaxActiveTiles)
			spawnTile(rand() % totalTiles.size()); // entre 0 y nMaxActiveTiles-1		
	}

	while (!activeTiles.empty())
	{
		GameObject* tile = activeTiles.front();

		if (!tile)
		{
			activeTiles.erase(activeTiles.begin());
			continue;
		}

		if (tile->getTransform().p.z + tileLength + deleteMargin < _player->getTransform().p.z)
		{
			recycleTile();
		}
		else
		{
			break;
		}
	}
	//if (int(_player->getSpeed()) % nMaxActiveTiles > 5)
	//{
	//	nMaxActiveTiles++;
	//}
}

void LayoutGenerator::addTileType(Tile::tileModel model)
{
	totalTiles.push_back(model);
}

void LayoutGenerator::spawnTile(int tileIndex)
{
    physx::PxVec3 position(0, 10, zSpawn);

    Tile* newTile = new Tile(
        totalTiles[tileIndex],
        position,
        tileSize
    );

    physx::PxTransform pose = newTile->getTransform();

    physx::PxTriangleMesh* triangleMesh =
        newTile->CreateCollisionMesh(
            _physics,
            _cooking
        );

    if (!triangleMesh)
    {
        std::cout << "Error creando colision del Tile"
            << std::endl;

        delete newTile;
        return;
    }

    physx::PxRigidStatic* actor =
        _physics->createRigidStatic(pose);

    if (!actor)
    {
        triangleMesh->release();
        delete newTile;
        return;
    }

    // Crear material.
    physx::PxMaterial* material = _physics->createMaterial(0.0f, 0.0f, 0.0f);

    if (!material)
    {
        triangleMesh->release();
        actor->release();
        delete newTile;
        return;
    }

    physx::PxTriangleMeshGeometry geometry(triangleMesh);

    physx::PxShape* shape =
        _physics->createShape(
            geometry,
            *material
        );

    if (!shape)
    {
        material->release();
        triangleMesh->release();
        actor->release();
        delete newTile;
        return;
    }

    actor->attachShape(*shape);

    _scene->addActor(*actor);
    newTile->SetStaticPhysicsActor(actor);

    shape->release();
    material->release();
    triangleMesh->release();

    activeTiles.push_back(newTile);

    zSpawn += tileLength;
}

void LayoutGenerator::recycleTile()
{
    if (activeTiles.empty())
        return;

    Tile* tile = activeTiles.front();

    activeTiles.pop_front();

    physx::PxRigidStatic* actor = tile->GetStaticPhysicsActor();

    if (actor && actor->getScene())
    {
        _scene->removeActor(*actor);
    }

    physx::PxVec3 newPosition(0, 10, zSpawn);

    tile->setPos(newPosition);

    if (actor)
    {
        actor->setGlobalPose(tile->getTransform());

        _scene->addActor(*actor);
    }

    activeTiles.push_back(tile);

    zSpawn += tileLength;
}

LayoutGenerator::~LayoutGenerator()
{
	for (GameObject* g : activeTiles)
	{
		if (g != nullptr)
			delete g;
	}

	activeTiles.clear();
}