#pragma once
#include "NetData.h"
#include <set>
//接続中のプレイヤーの情報
class CPlayerInfo
{
public:
	int netHandle{ -1 };

	//接続しているプレイヤーのデータ
	PlayerData playerData;
};

class CServer {
public:
	//ネットワークハンドル
	int netHandle{ -1 };
	//接続処理
	bool Accept(int);

	//接続中のプレイヤー情報
	CPlayerInfo PLAYER[4];

	//クライアントからデータ受信
	void Receive();

	//接続してきたプレイヤーを登録
	void New_Receive(ObjList&, int, CMap*);

	//クライアントの切断チェック
	void LostPlayer();

	//切断したプレイヤーのスロット解放処理
	void ReleasePlayer();

	//サーバーが管理している情報を全クライアントへ送信
	void SendAll(const ObjList&);

	//敵情報収集
	void SetEnemyData(const ObjList&, CNetDataAll&);

	//ボス情報収集
	void SetBossData(const ObjList&, CNetDataAll&);

	//現在使用中のの敵ID
	std::set<int> aliveEnemy;
	//現在使用中のボスID
	std::set<int>aliveBoss;

	//管理用敵IDの発行
	int GetNextEnemyID();

	//管理用ボスID発行
	int GetNextBossID();
};