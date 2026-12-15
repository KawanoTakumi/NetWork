//当たり判定関数
#include "CollisionUpdate.h"
#include "function.h"
#include "player.h"
#include "item.h"
#include "sword.h"
#include "bow.h"
#include "magic.h"
#include "SearchPlayer.h"

//当たり判定関数
//この関数を使用する場合、objIDについて取り扱いに注意すること
void CollisionUpDate(ObjList& base) {
	for (int i = 0; i < base.size(); i++) {
		BaseVector* a = base[i].get();
		for (int j = i + 1; j < base.size(); j++)
		{
			BaseVector* b = base[j].get();
			//ID順を統一
			//if(a==b)とif(b==a)は同じオブジェクトの判定になるので、ID順を統一する
			if (a->ID > b->ID) swap(a, b);

			//プレイヤーと敵の索敵範囲
			if (a->ID == (int)ObjID::PLAYER && b->ID == (int)ObjID::SEARCH) {
				Player_Search_Collision(a, b);
			}

			//プレイヤーと敵の当たり判定
			if (a->ID == (int)ObjID::PLAYER && b->ID == (int)ObjID::ENEMY) {
				Player_Enemy_Collision(a, b);
			}

			//プレイヤーと敵攻撃あたり判定
			if (a->ID == (int)ObjID::PLAYER && b->ID == (int)ObjID::ENEMY_PROJ) {
				Player_EnemyProj_Collision(a, b);
			}
			//プレイヤーとアイテム
			if (a->ID == (int)ObjID::PLAYER && b->ID == (int)ObjID::ITEM) {
				Player_Item_Collision(a, b);
			}

			//武器と敵
			if (a->ID == (int)ObjID::WEAPON && b->ID == (int)ObjID::ENEMY) {
				Enemy_Weapon_Collison(a, b);
			}

			//敵と敵
			if (a->ID == (int)ObjID::ENEMY && b->ID == (int)ObjID::ENEMY) {
				Enemy_Enemy_Collison(a, b);
			}
			/*
			例）
			IDがPLAYERとENEMYの場合
			if (a->ID == (int)ObjID::PLAYER && b->ID == (int)ObjID::ENEMY) {
				//判定処理
			}
			*/
		}
	}
}

void Player_Search_Collision(BaseVector* a, BaseVector* b)
{
	CSearchPlayer* search_p = dynamic_cast<CSearchPlayer*>(b);
	if (!search_p)return;
	int length = search_p->search_length;
	if (HitCheck_Box_Circle(a, b, length))
	{
		CDamageObj* target = dynamic_cast<CDamageObj*>(a);
		if (!target)return;
		//当たった場合
		search_p->target = target;
		search_p->InPlayer();
	}
}
void Player_Enemy_Collision(BaseVector* a, BaseVector* b)
{
	//判定処理
	if (HitCheck_Box2(a, b))
	{
		//当たった場合

		CDamageObj* player = dynamic_cast<CDamageObj*>(a);
		if (!player)return;
		Vector v{
			a->pos.x - b->pos.x,
			a->pos.y - b->pos.y
		};

		v = Vector_SetLength(v, 15);
		player->Damage(1, v);
	}
}

//プレイヤーと敵攻撃
void Player_EnemyProj_Collision(BaseVector* a, BaseVector* b)
{
	if (HitCheck_Box_Circle(a, b, 32))
	{
		CDamageObj* player = dynamic_cast<CDamageObj*>(a);
		if (!player)return;
		Vector v{
			a->pos.x - b->pos.x,
			a->pos.y - b->pos.y
		};

		v = Vector_SetLength(v, 15);
		player->Damage(1, v);
		b->FLAG = false;//当たったら削除
	}
}

//プレイヤーとアイテム
void Player_Item_Collision(BaseVector* a, BaseVector* b)
{
	if (HitCheck_Box2(a, b))
	{
		//アイテムオブジェクトにキャスト
		CItem* item = dynamic_cast<CItem*>(b);
		if (!item)return;
		//アイテムゲット処理
		item->GetItem(a);
	}
}

//敵と武器のあたり判定
void Enemy_Weapon_Collison(BaseVector* a, BaseVector* b)
{
	//敵のあたり判定の範囲
	float enemyRad = 32;

	//武器かどうかを調べる
	CWeaponBase* w = dynamic_cast<CWeaponBase*>(a);
	if (!w)return;
	//武器だった場合武器のIDを取得
	int WeaponID = w->GetWeaponID();

	//ID毎に武器の挙動を設定
	switch (WeaponID)
	{
	case 0://剣
	{
		CSword* s = dynamic_cast<CSword*>(a);
		if (!s)return;
		Point swordStart{ s->pos.x,s->pos.y };

		Point swordEnd
		{
			s->pos.x + cos(s->sprite.angle) * s->SWORD_LENGTH,
			s->pos.y + sin(s->sprite.angle) * s->SWORD_LENGTH
		};

		Point lp = Position_Closest_Line(b->pos, swordStart, swordEnd);

		float dx = b->pos.x - lp.x;
		float dy = b->pos.y - lp.y;
		float dist = sqrt(dx * dx + dy * dy);

		if (dist <= enemyRad)
		{
			CDamageObj* enemy = dynamic_cast<CDamageObj*>(b);
			if (!enemy)return;
			Vector v
			{
				enemy->pos.x - s->pos.x,
				enemy->pos.y - s->pos.y
			};
			v = Vector_SetLength(v, 15);
			enemy->Damage(s->calc_damage, v);
			;
		}
	}break;
	case 1://弓
	{
		CBow* bow = dynamic_cast<CBow*>(a);
		if (!bow)return;
		//弓と敵のあたり判定
		if (HitCheck_Box2(bow, b))
		{
			//敵を取得
			CDamageObj* enemy = dynamic_cast<CDamageObj*>(b);
			if (!enemy)return;
			//ノックバックの方向を計算
			Vector v
			{
				enemy->pos.x - bow->pos.x,
				enemy->pos.y - bow->pos.y
			};
			v = Vector_SetLength(v, 10);//剣よりノックバックしない
			enemy->Damage(bow->calc_damage, v);
			bow->FLAG = false;
		}
	}break;
	case 2://杖
	{
		CMagic* magic = dynamic_cast<CMagic*>(a);
		if (!magic)return;
		//弓と敵のあたり判定
		if (HitCheck_Box2(magic, b))
		{
			//敵を取得
			CDamageObj* enemy = dynamic_cast<CDamageObj*>(b);
			if (!enemy)return;
			//ノックバックの方向を計算
			Vector v
			{
				enemy->pos.x - magic->pos.x,
				enemy->pos.y - magic->pos.y
			};
			v = Vector_SetLength(v, 5);//弓よりノックバックしない
			enemy->Damage(magic->calc_damage, v);

		}


	}break;
	default:
	{

	}break;
	}
}

void Enemy_Enemy_Collison(BaseVector* a, BaseVector* b)
{
	if (HitCheck_Box2(a, b))
	{
		CDamageObj* enemy_a = dynamic_cast<CDamageObj*>(a);
		if (!enemy_a)return;
		CDamageObj* enemy_b = dynamic_cast<CDamageObj*>(b);
		if (!enemy_b)return;
		Vector v_a{
			a->pos.x - b->pos.x,
			a->pos.y - b->pos.y
		};

		Vector v_b{
			b->pos.x - a->pos.x,
			b->pos.y - a->pos.y
		};
		v_a = Vector_SetLength(v_a, 1);
		v_b = Vector_SetLength(v_b, 1);
		enemy_a->Damage(0, v_a);
		enemy_b->Damage(0, v_b);

	}
}