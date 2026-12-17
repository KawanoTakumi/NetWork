#include "client.h"
#include "player.h"
#include "function.h"

bool CClient::Connect(const IPDATA ip)
{
	//指定したIPアドレスとポートに接続
	netHandle = ConnectNetWork(ip, 40);//40...ポート番号
	if (netHandle != -1)
	{
		//ID受信処理
		ReceiveJoin();
		return true;
	}
	return false;
}

//PlayerID受信処理
void CClient::ReceiveJoin()
{
	while (true) {
		if (GetNetWorkDataLength(netHandle) > 0) {
			char str[512]{};

			//データ受信
			NetWorkRecv(netHandle, str, sizeof(CJoinData));
			CJoinData join;
			memcpy_s(&join, sizeof(join), str, sizeof(join));
			//受信データをIDにコピー
			myPlayerID = join.PlayerID;
			break;
		}
	}
}

//プレイヤーデータをサーバーへ送信
void CClient::Send(const ObjList& base)
{
	//playerオブジェクトを取得
	CPlayer* player = dynamic_cast<CPlayer*>(Get_obj(base, (int)ObjID::PLAYER));

	//送信データの準備
	char str[512]{ 0 };//送信のバッファデータ
	PlayerSendData data{};//送信データ

	if (player) {
		//プレイヤーの位置をコピー
		data.pos = player->pos;
		//プレイヤーの向き
		data.dir = player->Dir;
		//現在の武器種
		data.WeaponID = player->NowUseWeaponID;
		data.WeaponNo = player->NowUseWeaponNo;
		//発射方向
		data.ShotDir = player->old_vec;
		//プレイヤーのHP
		data.HP = player->hp;
		//プレイヤーの現在の攻撃力
		data.damage = player->calc_damage;
		//攻撃カウンタ
		data.attackCount = player->attackCount;
	}
	//送信用のバッファにコピー
	memcpy_s(str, sizeof(PlayerSendData), &data, sizeof(PlayerSendData));

	//サーバーへデータを送信
	NetWorkSend(netHandle, str, sizeof(PlayerSendData));
}

//データ受信処理
void CClient::Receive()
{
	//データが送られてきているかチェック
	if (GetNetWorkDataLength(netHandle) > 0) {
		char str[sizeof(CNetDataAll)];
		CNetDataAll data;
		//データ受信
		NetWorkRecv(netHandle, str, sizeof(CNetDataAll));
		//処理用データに変換
		memcpy_s(&data, sizeof(CNetDataAll), str, sizeof(CNetDataAll));

		//プレイヤーデータ更新
		for (int i = 0; i < PLAYER_NUM; i++) {
			PLAYER[i] = data.player[i];
		}

		//敵情報更新
		for (int i = 0; i < ENEMY_NUM; i++)
		{
			ENEMY[i] = data.enemy[i];
		}

		//ボス情報更新
		for (int i = 0; i < BOSS_NUM; i++)
		{
			BOSS[i] = data.boss[i];
		}

		//武器情報更新
		for (int i = 0; i < WEAPON_NUM; i++)
		{
			WEAPON[i] = data.weapon[i];
		}

		//宝物情報更新
		for (int i = 0; i < TREASURE_NUM; i++)
		{
			TREASURE[i] = data.treasure[i];
		}
	}
}