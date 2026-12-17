#include "server.h"
#include "net_player.h"
#include "player.h"
#include "function.h"
#include "EnemyBase.h"
#include "BossBase.h"
#include "WeaponBaseItem.h"
#include "TreasureBaseItem.h"

//接続処理
bool CServer::Accept(int port)
{
	//接続処理
	PreparationListenNetWork(port);
	netHandle = GetNewAcceptNetWork();

	if (netHandle == -1)return false;

	//接続があった場合、netHandleを保存
	//PLAYER.netHandle = netHandle;

	return true;
}

//サーバー側のプレイヤー情報へ登録
void CServer::New_Receive(ObjList& add_base, int _netHandle, CMap* _map) {
	//[0]はサーバー側のプレイヤー専用
	//空いているスロットを探して登録
	for (int i = 1; i < 4; i++) {
		if (PLAYER[i].netHandle == -1) {
			//接続したネットワークハンドルを保存
			PLAYER[i].netHandle = _netHandle;
			//接続状態を接続にする
			PLAYER[i].playerData.netState = NetState::CONNECTED;

			//接続したプレイヤーへIDを通知
			CJoinData join;
			join.PlayerID = i;
			//プレイヤーIDを設定
			PLAYER[i].playerData.PlayerID = i;
			//送信
			NetWorkSend(_netHandle, (char*)&join, sizeof(CJoinData));

			//新しく接続したプレイヤーオブジェクトを生成
			add_base.push_back(make_unique<CNet_Player>(&PLAYER[i].playerData, _map));
			break;
		}
	}
}

//データ受信
void CServer::Receive()
{
	//クライアントから受信するデータ
	PlayerSendData data{};

	for (int i = 1; i < 4; i++) {
		//受信データのチェック
		if (GetNetWorkDataLength(PLAYER[i].netHandle) > 0)
		{
			//データの受信
			NetWorkRecv(PLAYER[i].netHandle, (char*)&data, sizeof(PlayerSendData));

			//受信したデータをプレイヤー情報へ反映
			PLAYER[i].playerData.pos = data.pos;
			PLAYER[i].playerData.dir = data.dir;
			PLAYER[i].playerData.WeaponID = data.WeaponID;
			PLAYER[i].playerData.WeaponNo = data.WeaponNo;
			PLAYER[i].playerData.HP = data.HP;
			PLAYER[i].playerData.damage = data.damage;
			PLAYER[i].playerData.attackCount = data.attackCount;
			PLAYER[i].playerData.ShotDir = data.ShotDir;
		}
	}
}

//クライアントの切断チェック
void CServer::LostPlayer()
{
	//切断したネットワークハンドルを取得
	int	handle = GetLostNetWork();

	if (handle == -1)return;

	//切断したプレイヤーの接続状態を変更
	for (int i = 1; i < 4; i++) {
		if (PLAYER[i].netHandle == handle) {
			//切断状態にする
			PLAYER[i].playerData.netState = NetState::LOST;
			break;
		}
	}
}

//切断したプレイヤーのスロット開放処理
void CServer::ReleasePlayer() {
	for (int i = 1; i < 4; i++) {
		if (PLAYER[i].playerData.netState == NetState::LOST)
		{
			//通信終了
			CloseNetWork(PLAYER[i].netHandle);

			//スロットを空き状態にする
			PLAYER[i].netHandle = -1;
		}
	}
}

//サーバーが管理している情報を全クライアントへ送信
void CServer::SendAll(const ObjList& base)
{
	//送信データ
	CNetDataAll data{ 0 };

	RecordSPlayerData(base);

	//接続中のプレイヤー情報を送信データにコピー
	for (int i = 0; i < 4; i++) {
		data.player[i] = PLAYER[i].playerData;
	}

	SetEnemyData(base, data);
	SetBossData(base, data);
	SetWeaponData(base, data);
	SetTreasureData(base, data);

	//接続している全プレイヤーへ送信
	for (int i = 0; i < 4; i++) {
		//接続中の場合のみ送信
		if (PLAYER[i].netHandle != -1) {
			NetWorkSend(PLAYER[i].netHandle, (char*)&data, sizeof(CNetDataAll));
		}
	}
}

void CServer::RecordSPlayerData(const ObjList& base)
{
	//サーバーのプレイヤーをプレイヤー情報[0]に登録
	CPlayer* p = dynamic_cast<CPlayer*>(Get_obj(base, (int)ObjID::PLAYER));
	if (p) {
		PLAYER[0].playerData.PlayerID = 0;
		PLAYER[0].playerData.pos = p->pos;
		PLAYER[0].playerData.dir = p->Dir;
		PLAYER[0].playerData.WeaponID = p->NowUseWeaponID;
		PLAYER[0].playerData.WeaponNo = p->NowUseWeaponNo;
		PLAYER[0].playerData.HP = p->hp;
		PLAYER[0].playerData.damage = p->calc_damage;
		PLAYER[0].playerData.attackCount = p->attackCount;
		PLAYER[0].playerData.ShotDir = p->old_vec;
	}
}

//敵情報収集
void CServer::SetEnemyData(const ObjList& base, CNetDataAll& data)
{
	int no = 0;

	for (auto& obj : base)
	{
		EnemyBase* enemy = dynamic_cast<EnemyBase*>(obj.get());
		if (!enemy) continue;
		if (enemy->ID == (int)ObjID::ENEMY) {
			//管理用IDがまだ無ければ発行
			if (enemy->enemyID == -1) {
				enemy->enemyID = GetNextEnemyID();
				//発行した敵を使用中として登録
				aliveEnemy.insert(enemy->enemyID);
			}
			data.enemy[no].enemyID = enemy->enemyID;
			data.enemy[no].pos = enemy->pos;
			data.enemy[no].enemyHP = enemy->hp;
			data.enemy[no].enemyMaxHP = enemy->maxHp;
			data.enemy[no].enemyNo = enemy->No;
			no++;
		}
	}
}

void CServer::SetBossData(const ObjList& base, CNetDataAll& data)
{
	int no = 0;

	for (auto& obj : base)
	{
		BossBase* boss = dynamic_cast<BossBase*>(obj.get());
		if (!boss) continue;
		if (boss->ID == (int)ObjID::ENEMY) {
			//管理用IDがまだ無ければ発行
			if (boss->bossID == -1) {
				boss->bossID = GetNextBossID();
				//発行した敵を使用中として登録
				aliveBoss.insert(boss->bossID);
			}
			data.boss[no].bossID = boss->bossID;
			data.boss[no].pos = boss->pos;
			data.boss[no].bossHP = boss->hp;
			data.boss[no].bossDir = boss->Dir;
			data.boss[no].bossNo = boss->No;
			no++;
		}
	}
}

void CServer::SetWeaponData(const ObjList& base, CNetDataAll& data)
{
	int no = 0;

	for (auto& obj : base)
	{
		WeaponBaseItem* weapon = dynamic_cast<WeaponBaseItem*>(obj.get());
		if (!weapon)continue;
		if (weapon->ID == (int)ObjID::WEAPONITEM) {
			//管理用IDがまだ無ければ発行
			if (weapon->weaponID == -1) {
				weapon->weaponID = GetNextWeaponID();
				//発行した敵を使用中として登録
				aliveWeapon.insert(weapon->weaponID);
			}
			data.weapon[no].weaponID = weapon->weaponID;
			data.weapon[no].pos = weapon->pos;
			data.weapon[no].Weapon_ID = weapon->weapon_id;
			data.weapon[no].Weapon_NO = weapon->weapon_no;
			no++;
		}
	}
}

void CServer::SetTreasureData(const ObjList& base, CNetDataAll& data)
{
	int no = 0;

	for (auto& obj : base)
	{
		TreasureBaseItem* treasure = dynamic_cast<TreasureBaseItem*>(obj.get());
		if (!treasure)continue;
		if (treasure->ID == (int)ObjID::TREASUREITEM) {
			//管理用IDがまだ無ければ発行
			if (treasure->treasureID == -1) {
				treasure->treasureID = GetNextTreasureID();
				//発行した敵を使用中として登録
				aliveTreasure.insert(treasure->treasureID);
			}
			data.treasure[no].treasureID = treasure->treasureID;
			data.treasure[no].pos = treasure->pos;
			data.treasure[no].Treasure_ID = treasure->treasure_ID;
			no++;
		}
	}
}

int CServer::GetNextEnemyID()
{
	//管理用敵のIDを発行
	for (int i = 0; i < ENEMY_NUM; i++)
	{
		//使用中でなければIDを発行
		if (aliveEnemy.find(i) == aliveEnemy.end()) {
			return i;
		}
	}
	return -1;
}

int CServer::GetNextBossID()
{
	//管理用ボスIDを発行
	for (int i = 0; i < BOSS_NUM; i++)
	{
		//使用中でなければIDを発行
		if (aliveBoss.find(i) == aliveBoss.end()) {
			return i;
		}
	}
	return -1;
}

int CServer::GetNextWeaponID()
{
	//管理用武器IDを発行
	for (int i = 0; i < WEAPON_NUM; i++)
	{
		//使用中でなければIDを発行
		if (aliveWeapon.find(i) == aliveWeapon.end()) {
			return i;
		}
	}
	return -1;
}

int CServer::GetNextTreasureID()
{
	//管理用武器IDを発行
	for (int i = 0; i < TREASURE_NUM; i++)
	{
		//使用中でなければIDを発行
		if (aliveTreasure.find(i) == aliveTreasure.end()) {
			return i;
		}
	}
	return -1;
}