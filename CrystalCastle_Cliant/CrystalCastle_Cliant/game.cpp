//ゲームシーン
#include "game.h"
#include "CollisionUpdate.h"
#include "function.h"
#include "Resource.h"
#include "clear.h"

#include "player.h"
#include "TreasureBaseItem.h"
#include "WeaponBaseItem.h"
#include "EnemyBase.h"
#include "BossBase.h"

#include <set>

IPDATA IP_set();//ip入力用の関数
IPDATA ip;//接続先のipアドレス

int timer{ 0 };

//コンストラクタ
CGame::CGame(CManager* p) :CScene(p){
	map = make_unique<CMap>();

	//プレイヤー
	base.push_back(make_unique<CPlayer>(map.get()));


	//マップ内に宝物を設置
	//Point _p{0,0};
	//for (int i = 0; i < MAX_TREASURE_COUNT; i++)
	//{
	//	_p.x = Range_Random_Number(0, map->MAP_SIZE_X);
	//	_p.y = Range_Random_Number(0, map->MAP_SIZE_Y);

	//	//移動不可の場所には置かない
	//	if (!map->CanMove(_p, 32, 32))
	//	{
	//		i--;
	//		continue;
	//	}
	//	//宝物生成
	//	base.push_back(make_unique<TreasureBaseItem>(Range_Random_Number(0, 23), _p, map.get()));
	//}

	//マップ内に武器を設置
	//for (int i = 0; i < 60; i++)
	//{
	//	_p.x = Range_Random_Number(0, map->MAP_SIZE_X);
	//	_p.y = Range_Random_Number(0, map->MAP_SIZE_Y);
	//	//移動不可の場所には置かない
	//	if (!map->CanMove(_p, 32, 32))
	//	{
	//		i--;
	//		continue;
	//	}
	//	//武器を生成
	//	base.push_back(make_unique<WeaponBaseItem>(Range_Random_Number(0,2), Range_Random_Number(0, WEAPON_SIZE), _p, map.get()));
	//}
	
	//特殊ブロック生成
	//map->Map_Create(base);//特殊マップオブジェクト（リスポーン位置）

	//接続先のipアドレス設定
	ip = IP_set();

	//接続処理
	int time{ 5 };
	while (time > 0) {
		//接続するまでループ
		//ネットワークハンドルの取得
		if (client.Connect(ip))break;//接続処理
		ClearDrawScreen();
		time--;
		drawText(0, 0, 0xffffff, "接続中・・・%d", time, 30);
		ScreenFlip();
	}

}

//更新処理
int CGame::UpDate(){
	ObjList add_list;//追加処理用オブジェクトリスト

	//データの送信
	timer++;
	if (timer >= 3) {
		client.Send(base);
		timer = 0;
	}

	//マップ更新
	map->Map_Update(base, add_list);

	//データ受信更新
	client.Receive();

	//更新
	for (auto& obj : base)	
		obj->Action(base,add_list);

	//接続プレイヤーのチェック
	for (int i = 0; i < 4; i++) {
		//自分のIDはスキップ
		if (i == client.myPlayerID)continue;
		//接続中のプレイヤーかチェック
		if (client.PLAYER[i].PlayerID != -1) {
			//すでにプレイヤーが生成されているかチェック
			if (GetNetPlayer(base, i) == nullptr) {
				//NetPlayerを生成
				add_list.push_back(make_unique<CNet_Player>(i, &client.PLAYER[i], map.get()));
			}
		}
	}

	//敵の生成チェック
	{
		std::set<int> aliveEnemy;

		for (int i = 0; i < 256; i++) {

			if (client.ENEMY[i].enemyID == -1)continue;

			aliveEnemy.insert(client.ENEMY[i].enemyID);

			//該当するIDの敵を検索
			EnemyBase* enemy = FindEnemy(client.ENEMY[i].enemyID);

			if (!enemy)
			{
				//該当オブジェクト無し
				//敵の生成
				add_list.push_back(make_unique<EnemyBase>(client.ENEMY[i].pos,
					map.get(),
					client.ENEMY[i].enemyID,
					client.ENEMY[i].enemyNo,
					client.ENEMY[i].enemyHP));
			}
			else
			{
				//該当オブジェクトあり
				//データ更新
				enemy->pos = client.ENEMY[i].pos;
				enemy->hp = client.ENEMY[i].enemyHP;
				enemy->maxHp = client.ENEMY[i].enemyMaxHP;
				enemy->No = client.ENEMY[i].enemyNo;
				enemy->ID = client.ENEMY[i].enemyID;
			}
		}
	}

	//ボスの生成チェック
	{
		std::set<int> aliveBoss;

		for (int i = 0; i < 4; i++)
		{
			if (client.BOSS[i].bossID == -1)continue;

			aliveBoss.insert(client.BOSS[i].bossID);

			//該当するIDのボスを取得
			BossBase* boss = FindBoss(client.BOSS[i].bossID);

			if (!boss)
			{
				//該当オブジェクト無し
				//ボスの生成
				add_list.push_back(make_unique<BossBase>(client.BOSS[i].pos,
					map.get(),
					client.BOSS[i].bossID,
					client.BOSS[i].bossNo,
					client.BOSS[i].bossHP));
			}
			else
			{
				//該当オブジェクトあり
				//データを入れなおす
				boss->pos = client.BOSS[i].pos;
				boss->hp = client.BOSS[i].bossHP;
				boss->No = client.BOSS[i].bossNo;
				boss->ID = client.BOSS[i].bossID;
				boss->Dir = client.BOSS[i].bossDir;
			}
		}
	}

	//武器の生成チェック
	{
		std::set<int> aliveWeapon;

		for (int i = 0; i < 4; i++)
		{
			if (client.WEAPON[i].weaponID == -1)continue;

			aliveWeapon.insert(client.WEAPON[i].weaponID);

			//該当するIDのボスを取得
			WeaponBaseItem* weapon = FindWeapon(client.WEAPON[i].weaponID);

			if (!weapon)
			{
				//該当オブジェクト無し
				//武器の生成
				add_list.push_back(make_unique<WeaponBaseItem>(client.WEAPON[i].weaponID,client.WEAPON[i].Weapon_ID, client.WEAPON[i].Weapon_NO, client.WEAPON[i].pos, map.get()));
			}
			else
			{
				//該当オブジェクトあり
				//データを入れなおす
				weapon->pos = client.WEAPON[i].pos;
				weapon->weaponID = client.WEAPON[i].weaponID;
				weapon->weapon_id = client.WEAPON[i].Weapon_ID;
				weapon->weapon_no = client.WEAPON[i].Weapon_NO;
			}
		}
	}

	//宝物の生成チェック
	{
		std::set<int> aliveTreasure;

		for (int i = 0; i < 4; i++)
		{
			if (client.TREASURE[i].treasureID == -1)continue;

			aliveTreasure.insert(client.TREASURE[i].treasureID);

			//該当するIDのボスを取得
			TreasureBaseItem* treasure = FindTreasure(client.TREASURE[i].treasureID);

			if (!treasure)
			{
				//該当オブジェクト無し
				//宝物の生成
				add_list.push_back(make_unique<TreasureBaseItem>(client.TREASURE[i].treasureID,client.TREASURE[i].Treasure_ID, client.TREASURE[i].pos, map.get()));
			}
			else
			{
				//該当オブジェクトあり
				//データを入れなおす
				treasure->pos = client.TREASURE[i].pos;
				treasure->treasureID = client.TREASURE[i].treasureID;
				treasure->treasure_ID = client.TREASURE[i].Treasure_ID;
			}
		}
	}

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
}

CGame::~CGame()
{

}

EnemyBase* CGame::FindEnemy(int id)
{
	for (auto& obj : base) 
	{
		EnemyBase* enemy = dynamic_cast<EnemyBase*>(obj.get());
		if(enemy)
		{

			//同じIDがある場合
			if (enemy->enemyID == id)
				return dynamic_cast<EnemyBase*>(obj.get());
		}
	}
	return nullptr;
}

BossBase* CGame::FindBoss(int id)
{
	for (auto& obj : base)
	{
		BossBase* boss = dynamic_cast<BossBase*>(obj.get());
		if (boss)
		{

			//同じIDがある場合
			if (boss->bossID == id)
				return dynamic_cast<BossBase*>(obj.get());
		}
	}
	return nullptr;
}

WeaponBaseItem* CGame::FindWeapon(int id)
{
	for (auto& obj : base)
	{
		WeaponBaseItem* weapon = dynamic_cast<WeaponBaseItem*>(obj.get());
		if (weapon)
		{

			//同じIDがある場合
			if (weapon->weaponID == id)
				return dynamic_cast<WeaponBaseItem*>(obj.get());
		}
	}
	return nullptr;
}

TreasureBaseItem* CGame::FindTreasure(int id)
{
	for (auto& obj : base)
	{
		TreasureBaseItem* treasure = dynamic_cast<TreasureBaseItem*>(obj.get());
		if (treasure)
		{

			//同じIDがある場合
			if (treasure->treasureID == id)
				return dynamic_cast<TreasureBaseItem*>(obj.get());
		}
	}
	return nullptr;
}

//c++17 Releaseでerase_ifでエラーが出る場合こちらを利用するかコンパイルバージョンを変更
/*
base.erase(remove_if(base.begin(), base.end(), [](const unique_ptr<BaseVector>& base)
	{return !base->FLAG;}),
	base.end());
*/