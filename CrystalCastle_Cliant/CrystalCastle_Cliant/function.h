#pragma once
#include "2D_function.h"
#include "3D_function.h"
#include "library_function.h"

#include "net_player.h"

//描画用座標変換（ワールド座標→画面座標）
Point CameraToScreen(Point, Point);

//ほかのプレイヤーの存在チェック
CNet_Player* GetNetPlayer(const ObjList&, int);

//体力バー
void DrawHpBar(Point p, int hp, int maxhp);//位置,現在のHP,最大HP
void DrawCustomHpBar(Point, int, int,int,int,int,int);//位置,現在のHP,最大HP,バックカラー、フロントカラー,幅、高さ
