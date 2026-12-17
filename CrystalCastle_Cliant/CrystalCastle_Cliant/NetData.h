#pragma once
#include "objBase.h"
const int PLAYER_NUM{ 4 };
const int ENEMY_NUM{ 256 };
const int BOSS_NUM{ 4 };
const int WEAPON_NUM{ 60 };
const int TREASURE_NUM{ 100 };

//IDを通知するデータ
struct CJoinData {
	int PlayerID{ -1 };
};

//通信するプレイヤーデータ
struct PlayerSendData {
	// 位置情報
	Point pos;
	// 向き
	int dir{ -1 };
	// 武器種
	int WeaponID{ -1 };
	int WeaponNo{ -1 };
	//発射方向
	Vector ShotDir{ 0,0 };
	// HP
	int HP{ -1 };
	//攻撃力
	int damage{ -1 };
	//攻撃カウンタ
	int attackCount{ 0 };
};

//プレイヤーデータ
struct PlayerData {
	//プレイヤーのID
	int PlayerID{ -1 };
	// 位置情報
	Point pos{ 0,0 };
	// 向き
	int dir{ -1 };
	// 武器種
	int WeaponID{ -1 };
	int WeaponNo{ -1 };
	//発射方向
	Vector ShotDir{ 0,0 };
	// HP
	int HP{ -1 };
	//攻撃力
	int damage{ -1 };
	//攻撃カウンタ
	int attackCount{ 0 };
	//接続状態
	NetState netState{ NetState::CONNECTED };
};

//敵データ
struct EnemyData {
	//位置
	Point pos{ 0,0 };
	//敵のID
	int enemyID{ -1 };
	//敵のNo
	int enemyNo{ -1 };
	//向き
	int enemyDir{ -1 };
	//HP
	int enemyHP{ -1 };
	//最大HP
	int enemyMaxHP{ -1 };
	//攻撃力
	int enemyDamage{ -1 };
};

//ボスデータ
struct BossData
{
	//位置
	Point pos{ 0,0 };
	//ボスのID
	int bossID{ -1 };
	//ボスのNo
	int bossNo{ -1 };
	//向き
	int bossDir{ -1 };
	//HP
	int bossHP{ -1 };

};

//武器データ
struct WeaponData
{
	//位置
	Point pos{ 0,0 };
	//武器のID
	int weaponID{ -1 };
	//武器種
	int Weapon_ID{ -1 };
	int Weapon_NO{ -1 };
};

//宝物データ
struct TreasureData
{
	//位置
	Point pos{ 0,0 };
	//宝物のID
	int treasureID{ -1 };
	//宝物の種類
	int Treasure_ID{ -1 };
};

//サーバーから送信するデータ
struct CNetDataAll {
	//プレイヤー情報
	PlayerData player[4];
	//敵情報
	EnemyData enemy[256];
	//ボス情報
	BossData boss[4];
	//武器情報
	WeaponData weapon[60];
	//宝物情報
	TreasureData treasure[100];
};