#include "function.h"

//描画用座標変換（ワールド座標→画面座標）
Point CameraToScreen(Point p, Point cp) {
	p.x = p.x - cp.x;
	p.y = p.y - cp.y;
	return p;
}

//ほかのプレイヤーの生存チェック
CNet_Player* GetNetPlayer(const ObjList& base, int ID) {
	for (auto& obj : base) {
		//CNet_Player以外はスキップ
		if (obj->ID != (int)ObjID::NETPLAYER)continue;

		CNet_Player* p = (CNet_Player*)obj.get();
		//指定したIDのプレイヤーを見つけた場合
		if (p->netID == ID)return p;
	}

	//指定したIDのプレイヤーが存在しない場合
	return nullptr;
}

//体力バー(位置,現在HP,最大HP)
void DrawHpBar(Point p, int hp, int maxhp) {
	int barWidth = 50;
	int barHeight = 5;

	float rate = (float)hp / maxhp;
	if (rate < 0)
		rate = 0;

	int x = p.x - barWidth / 2;
	int y = p.y + 30;

	//バー全体(グレー）
	DrawLine(
		x, y,
		x + barWidth, y,
		0x646464,
		barHeight
	);
	//残り体力
	DrawLine(
		x, y,
		x + (int)(barWidth * rate), y,
		0x00ff00,
		barHeight
	);
}

//体力バー(位置,現在HP,最大HP)
void DrawCustomHpBar(Point p, int hp, int maxhp, int back_color, int front_color,int width = 50,int height = 5) {
	int barWidth = width;
	int barHeight = height;
	
	float rate = (float)hp / maxhp;
	if (rate < 0)
		rate = 0;

	int x = p.x - barWidth / 2;
	int y = p.y + 30;

	//バー全体
	DrawLine(
		x, y,
		x + barWidth, y,
		back_color,
		barHeight
	);
	//残り体力
	DrawLine(
		x, y,
		x + (int)(barWidth * rate), y,
		front_color,
		barHeight
	);
}
