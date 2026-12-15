#pragma once
#include "NetData.h"

class CClient
{
public:
	//自分のID
	int myPlayerID{ -1 };

	//接続中のプレイヤー情報
	PlayerData PLAYER[4];
	
	//敵の情報
	EnemyData ENEMY[256];

	//ボスの情報
	BossData BOSS[4];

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
