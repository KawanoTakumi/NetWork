#pragma once
#include "damageObj.h"
#include "NPCBase.h"
#include "SearchPlayer.h"

class CEnemyData {
public:
	int enemyID{ -1 };
};

class EnemyBase : public NPCBase,public CEnemyData
{
public:
	//向き
	enum DIR { DOWN, LEFT, RIGHT, UP };

	EnemyBase(Point, CMap*, int, int, int);
	EnemyBase(Point, CMap*,int,int);
	int Action(const ObjList&, ObjList&);
	void Draw();


	const float MAX_SHOOT_TIMER = 80.0f;

	CDamageObj* target{ nullptr };//追尾するターゲット
	bool create_search_obj{false};//探索用のオブジェクトを生成したか
	float move_speed{ 1.3f };
	int No{0};
};