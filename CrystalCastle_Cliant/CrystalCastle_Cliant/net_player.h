#pragma once
#include "objBase.h"
#include "damageObj.h"
#include "map.h"
#include "NetData.h"


class CNet_Player :public CDamageObj
{
public:
	//対応するプレイヤーのID
	int netID{ -1 };

	CNet_Player(int,PlayerData*, CMap*);

	int Action(const ObjList&, ObjList&);
	void Draw();

	//通信で受信したプレイヤーデータを参照
	PlayerData* data{ nullptr };

	//キーの状態保存
	char key[256]{ 0 };

	//攻撃中フレーム
	int att_frame{ 0 };
	//攻撃カウント
	int attackCount{ 0 };

	//レベル
	int lv{ 1 };
	//経験値
	int exp{ 0 };
	//攻撃力
	int base_damage{ 0 };//基礎
	int calc_damage{ 0 };//最終
	//リスポーン処理
	void Respawn();

	//攻撃処理
	void Attack(ObjList&);

	PlayerState state{ PlayerState::NORMAL };
	int deadTimer{ 0 };

	Vector old_vec = { 0,0 };
	int NowUseWeaponID = 0;//現在装備中の武器の種類ID
	int NowUseWeaponNo = 0;//現在装備中の武器の番号ID
	void GetNewWeapon(int NewWeaponID, int NewWeaponNo, ObjList& add_base);//地面で当たった武器を拾う
	//HP確認
	int CheckHP(int);
	int CheckHP(int, int);
	//経験値取得
	void GetEXP(int);
	//レベル計算
	void GetLevel(int);
	//最終攻撃力計算
	void CalcDamage(int, int);

	//SE
	int player_att_SE{ -1 };
	int player_damage_SE{ -1 };
	int player_down_SE{ -1 };

	//画面切り替え
	bool is_view_status = false;//ステータス表示

};