#pragma once
#include "objBase.h"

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
	int dir{ (int)DIR::DOWN };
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

//サーバーから送信するデータ
struct CNetDataAll {
	//プレイヤー情報
	PlayerData player[4];
};