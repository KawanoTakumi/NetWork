#include "spawnPoint.h"
#include "function.h"
#include "EnemyBase.h"
#include "BossBase.h"

CSpawnPoint::CSpawnPoint(Point p, int no,int _id,CMap* _map) {
	sprite.img = Resource::map_cave_Img;

}

int CSpawnPoint::Action(const ObjList& base, ObjList& add_base)
{

	return 0;
}

void CSpawnPoint::Draw()
{

}