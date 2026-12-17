#include "BossBase.h"
#include "function.h"
#include "spawnPoint.h"
#include "expItem.h"
#include "healitem.h"
#include "EnemyProjectile.h"

BossBase::BossBase(Point p, CMap* _map, int _ID, int _No,int _HP)
{
	sprite.img = Resource::Boss_Img;
	No = _No;
	bossID = _ID;
	sprite.cutX = No * 64;
	sprite.cutY = 0;

	sprite.width = ImgWidth = 64;
	sprite.height = ImgHeight = 64;

	HP(_HP);//HP初期化

	//マップ情報
	map = _map;
	//位置情報
	pos = p;

	ID = (int)ObjID::ENEMY;
	pri = ID;
	//最初の移動方向を設定
	switch (Range_Random_Number(0, 3))
	{
	case 0: vec.x = 0; vec.y = -move_speed; break;//上
	case 1: vec.x = 0; vec.y = move_speed; break;//下
	case 2: vec.x = move_speed; vec.y = 0; break;//右
	case 3: vec.x = -move_speed; vec.y = 0; break;//左
	}
}

int BossBase::Action(const ObjList& base, ObjList& add_base)
{
	return 0;
}

void BossBase::Draw()
{
	//描画位置を計算
	Point draw_pos = CameraToScreen(pos, map->camera);

	DrawCustomHpBar(draw_pos, hp, maxHp, 0xeeeeee, 0xee02ee,120,9);

	//描画向き	
	sprite.LR_reverse_flag = false;
	sprite.UD_reverse_flag = false;

	sprite.Draw(draw_pos.x, draw_pos.y);
}
