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


EnemyBase::EnemyBase(Point p, CMap* _map,int _ID,int _No)
{
	sprite.img = Resource::enemy5Img;

	sprite.cutX = No * 64;
	sprite.cutY = 0;

	sprite.width = ImgWidth = 32;
	sprite.height = ImgHeight = 32;

	HP(No * 3 + 3);//HP初期化
	//敵IDを設定
	enemyID = _ID;
	//敵のNo
	No = _No;
	//マップ情報
	map = _map;
	//位置情報
	pos = p;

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
	//プレイヤー探索用のオブジェクトを生成
	if (!create_search_obj)
	{
		add_base.push_back(make_unique<CSearchPlayer>(this,map));
		create_search_obj = true;
	}
	
	//移動処理（ノックバックとは別）
	{
		//サブステップ判定処理
		//処理回数を求める
		int step = (int)max(abs(vec.x), abs(vec.y));
		step = max(step, 1);
		//1ステップの移動距離を計算
		float moveX = vec.x / step;
		float moveY = vec.y / step;
		bool isHit = false;
		//ステップ判定
		for (int i = 0; i < step; i++)
		{
			//マップ判定
			Point nextPos = pos;
			nextPos.x += moveX;
			nextPos.y += moveY;

			if (map->CanMove(nextPos, sprite.width, sprite.height)) {
				UpdateDir(nextPos);//移動方向を求める
				pos = nextPos;
			}
			else {
				//当たったと判定
				isHit = true;
			}
			nextPos = pos;
		}
		//当たった場合移動方向を再設定する
		if (isHit) {
			switch (Range_Random_Number(0, 3))
			{
			case 0: vec.x = 0; vec.y = -move_speed; break;//上
			case 1: vec.x = 0; vec.y = move_speed; break;//下
			case 2: vec.x = move_speed; vec.y = 0; break;//右
			case 3: vec.x = -move_speed; vec.y = 0; break;//左
			}
		}
		//アニメーション
		animTimer++;
		if (animTimer >= 15)
		{
			animTimer = 0;
			animFrame++;
			if (animFrame > 1)
				animFrame = 0;
		}
		sprite.cutX = animFrame * sprite.width + (No*64);

		if (Dir == LEFT || Dir == RIGHT) sprite.cutY = 32;
		if (Dir == UP || Dir == DOWN) sprite.cutY = 0;

	}
	HomingPlayer();

	//無敵時間
	if (damageCoolTime > 0)damageCoolTime--;
	//ノックバック処理
	if (UpdateKnockBack(map))return 0;

	//弾丸発射処理
	shoot_timer--;
	if (shoot_timer < 0)
	{
		if (shoot_count < 2)
		{

			Shoot(add_base,NPCBase::PROJ_ID::BULLET,0,false);
		}
		else
		{
			//固有技
			if(No == 3)
			Mul_Shoot(add_base,30,1, NPCBase::PROJ_ID::BULLET,2,false);

			switch (No)
			{
			default:
				break;
			case 3:
				Mul_Shoot(add_base, 30, 1, NPCBase::PROJ_ID::BULLET, 2, false);
				break;
			}

			shoot_count = 0;
		}
		shoot_timer = MAX_SHOOT_TIMER;
		shoot_count++;
	}

	//HPがなくなった場合、オブジェクト解除
	if (hp <= 0) {
		FLAG = false;
	}
	return 0;
}

void EnemyBase::Draw()
{
	//描画位置を計算
	Point draw_pos = CameraToScreen(pos, map->camera);
	DrawFormatString(draw_pos.x, draw_pos.y, 0xffffff, "ID = %d", enemyID);
	//体力ゲージ
	DrawCustomHpBar(draw_pos, hp, maxHp,0xeeeeee,0x04ff08,50,5);

	//描画向き	
	sprite.LR_reverse_flag = false;
	sprite.UD_reverse_flag = false;
	if (Dir == LEFT)sprite.LR_reverse_flag = true;
	if (Dir == DOWN)sprite.UD_reverse_flag = true;

	sprite.Draw(draw_pos.x, draw_pos.y);
}
