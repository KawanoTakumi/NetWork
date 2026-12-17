#pragma once
#include "NetData.h"

class CClient
{
public:
	//自分のID
	int myPlayerID{ -1 };

	//接続中のプレイヤー情報
	PlayerData PLAYER[PLAYER_NUM];
	
	//敵の情報
	EnemyData ENEMY[ENEMY_NUM];

	//ボスの情報
	BossData BOSS[BOSS_NUM];

	//武器の情報
	WeaponData WEAPON[WEAPON_NUM];

	//宝物の情報
	TreasureData TREASURE[TREASURE_NUM];

	//ネットワークハンドル
	int netHandle{ -1 };

	//初回接続
	bool Connect(const IPDATA ip);
	
	//ID受信処理
	void ReceiveJoin();

	//データの送信
	void Send(const ObjList&);

	//受信処理
	void Receive();
};
