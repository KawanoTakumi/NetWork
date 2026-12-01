//ゲームシーン
#include "game.h"
#include "CollisionUpdate.h"
#include "function.h"
#include "Resource.h"
#include "clear.h"

#include "player.h"
#include "TreasureBaseItem.h"
#include "WeaponBaseItem.h"

//コンストラクタ
CGame::CGame(CManager* p) :CScene(p){
	//画像読み込み
	Resource::Load();

	map = make_unique<CMap>();

	//プレイヤー
	base.push_back(make_unique<CPlayer>(map.get()));


	//マップ内に宝物を設置
	Point _p{0,0};
	for (int i = 0; i < MAX_TREASURE_COUNT; i++)
	{
		_p.x = Range_Random_Number(0, map->MAP_SIZE_X);
		_p.y = Range_Random_Number(0, map->MAP_SIZE_Y);

		//移動不可の場所には置かない
		if (!map->CanMove(_p, 32, 32))
		{
			i--;
			continue;
		}
		//宝物生成
		base.push_back(make_unique<TreasureBaseItem>(Range_Random_Number(0, 23), _p, map.get()));
	}

	//マップ内に武器を設置
	for (int i = 0; i < 60; i++)
	{
		_p.x = Range_Random_Number(0, map->MAP_SIZE_X);
		_p.y = Range_Random_Number(0, map->MAP_SIZE_Y);
		//移動不可の場所には置かない
		if (!map->CanMove(_p, 32, 32))
		{
			i--;
			continue;
		}
		//武器を生成
		base.push_back(make_unique<WeaponBaseItem>(Range_Random_Number(0,2), Range_Random_Number(0, WEAPON_SIZE), _p, map.get()));
	}
	
	//特殊ブロック生成
	map->Map_Create(base);//特殊マップオブジェクト（リスポーン位置）

}

//更新処理
int CGame::UpDate(){
	ObjList add_list;//追加処理用オブジェクトリスト

	//データ受信チェック
	server.Receive();

	//切断チェック
	server.LostPlayer();

	//接続処理
	if (server.Accept(40))
	{
		//新しい接続処理
		server.New_Receive(add_list, server.netHandle, map.get());
	}

	//マップ更新
	map->Map_Update(base, add_list);

	//更新
	for (auto& obj : base)	
		obj->Action(base,add_list);

	//オブジェクト追加処理
	for (auto& obj : add_list)
		base.push_back(move(obj));

	//当たり判定処理
	CollisionUpDate(base);

	bool a = false;
	//クリア判定
	//if (G_BOSS_COUNT <= 0)
	if (CheckHitKey(KEY_INPUT_1))
	{
		G_SCORE = 10;
		manager->Scene_Change(make_unique<CClear>(manager));
		return 0;
	}


	//削除処理
	erase_if(base, [](const auto& obj) {return !obj->FLAG; });

	//オブジェクトのソート処理(クイックソート)指定したインデックス間
	ObjSort_Quick(base, 0, base.size() - 1);

	//切断したプレイヤーのスロット開放
	server.ReleasePlayer();

	//サーバーが管理している情報を送信
	server.SendAll(base);

	return 0;
}

//描画処理
void CGame::Draw()
{
	//DrawBox(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, 0x6b8d1c, true);

	//マップの描画
	map->Draw();

	for (auto& obj : base) obj->Draw();

	SetFontSize(16);
	//オブジェクト個数
	DrawFormatString(0, 0, GetColor(255, 255, 255), "Object_Count = %d", base.size());
	DrawFormatString(0, 32, GetColor(255, 255, 0), "SCORE = %d", G_SCORE);

	//デバッグ用
	DrawFormatString(240, 0, GetColor(255, 255, 255), "Boss_Count = %d", G_BOSS_COUNT);

	IPDATA IP;
	//起動端末のIPアドレス取得
	GetMyIPAddress(&IP, 1, NULL);
	DrawFormatString(0, WINDOW_HEIGHT - 20, 0xffffff,
		"この端末のIPアドレス %d:%d:%d:%d",
		IP.d1, IP.d2, IP.d3, IP.d4);
}

CGame::~CGame()
{
	Resource::Release();
}

//c++17 Releaseでerase_ifでエラーが出る場合こちらを利用するかコンパイルバージョンを変更
/*
base.erase(remove_if(base.begin(), base.end(), [](const unique_ptr<BaseVector>& base)
	{return !base->FLAG;}),
	base.end());
*/