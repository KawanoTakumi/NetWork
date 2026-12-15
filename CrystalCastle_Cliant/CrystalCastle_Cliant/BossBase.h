#pragma once
#include "NPCBase.h"
#include "SearchPlayer.h"

class CBossData
{
public:
	int bossID{-1};
};

class BossBase : public NPCBase ,public CBossData
{
public:
	//Œü‚«
	enum DIR { DOWN, LEFT, RIGHT, UP };

	BossBase(Point, CMap*,int, int,int);
	int Action(const ObjList&, ObjList&);
	void Draw();

	CSpawnPoint* spawn{ nullptr };
	float move_speed{ 1.3f };
	int No{ 0 };
};