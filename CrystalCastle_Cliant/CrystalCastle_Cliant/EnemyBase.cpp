#include "EnemyBase.h"
#include "function.h"
#include "spawnPoint.h"
#include "expItem.h"
#include "healitem.h"
#include "EnemyProjectile.h"

EnemyBase::EnemyBase(Point p, CMap* _map, int _ID, int _No, int _Hp)
{
	sprite.img = Resource::enemy5Img;

	sprite.cutX = No * 64;
	sprite.cutY = 0;

	sprite.width = ImgWidth = 32;
	sprite.height = ImgHeight = 32;

	HP(_Hp);//HP初期化
	//敵IDを設定
	enemyID = _ID;
	//敵のNo
	No = _No;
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


EnemyBase::EnemyBase(Point p, CMap* _map,int _ID,int _No)
{
	//敵IDを設定
	enemyID = _ID;
	//敵のNo
	No = _No;
	//マップ情報
	map = _map;
	//位置情報
	pos = p;

	sprite.img = Resource::enemy5Img;

	sprite.cutX = No * 64;
	sprite.cutY = 0;

	sprite.width = ImgWidth = 32;
	sprite.height = ImgHeight = 32;

	HP(No * 3 + 3);//HP初期化

	ID = (int)ObjID::ENEMY;
	pri = 2;

	//最初の移動方向を設定
	switch (Range_Random_Number(0, 3))
	{
	case 0: vec.x = 0; vec.y = -move_speed; break;//上
	case 1: vec.x = 0; vec.y = move_speed; break;//下
	case 2: vec.x = move_speed; vec.y = 0; break;//右
	case 3: vec.x = -move_speed; vec.y = 0; break;//左
	}
}

int EnemyBase::Action(const ObjList& base, ObjList& add_base)
{
	return 0;
}

void EnemyBase::Draw()
{
	//描画位置を計算
	Point draw_pos = CameraToScreen(pos, map->camera);
	//体力ゲージ
	DrawCustomHpBar(draw_pos, hp, maxHp,0xeeeeee,0x04ff08,50,5);

	//描画向き	
	sprite.LR_reverse_flag = false;
	sprite.UD_reverse_flag = false;
	if (Dir == LEFT)sprite.LR_reverse_flag = true;
	if (Dir == DOWN)sprite.UD_reverse_flag = true;

	sprite.Draw(draw_pos.x, draw_pos.y);
}
