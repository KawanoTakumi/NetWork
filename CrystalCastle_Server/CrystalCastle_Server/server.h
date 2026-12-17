#pragma once
#include "NetData.h"
#include <set>

const int PLAYER_NUM{ 4 };
const int ENEMY_NUM{ 256 };
const int BOSS_NUM{ 4 };
const int WEAPON_NUM{ 60 };
const int TREASURE_NUM{ 100 };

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
	CPlayerInfo PLAYER[PLAYER_NUM];

	//クライアントからデータ受信
	void Receive();

	//接続してきたプレイヤーを登録
	void New_Receive(ObjList&, int, CMap*);

	//クライアントの切断チェック
	void LostPlayer();

	//切断したプレイヤーのスロット解放処理
	void ReleasePlayer();

#pragma region データ送信系
	//サーバーが管理している情報を全クライアントへ送信
	void SendAll(const ObjList&);
	//サーバーのプレイヤー情報を登録
	void RecordSPlayerData(const ObjList&);

#pragma endregion

#pragma region 送信するデータを収集系
	//敵情報収集
	void SetEnemyData(const ObjList&, CNetDataAll&);
	//ボス情報収集
	void SetBossData(const ObjList&, CNetDataAll&);
	//武器情報収集
	void SetWeaponData(const ObjList&, CNetDataAll&);
	//宝物情報収集
	void SetTreasureData(const ObjList&, CNetDataAll&);

#pragma endregion

#pragma region データ通信用のID発行系
	//現在使用中の敵ID
	std::set<int> aliveEnemy;
	//現在使用中のボスID
	std::set<int> aliveBoss;
	//現在使用中の武器ID
	std::set<int> aliveWeapon;
	//現在使用中の宝物ID
	std::set<int> aliveTreasure;

	//管理用敵IDの発行
	int GetNextEnemyID();
	//管理用ボスID発行
	int GetNextBossID();
	//管理用武器IDの発行
	int GetNextWeaponID();
	//管理用宝物IDの発行
	int GetNextTreasureID();

#pragma endregion
};