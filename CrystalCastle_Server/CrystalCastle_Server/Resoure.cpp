//リロース
#include "Resource.h"

int Resource::playerImg;
int Resource::effectImg;
int Resource::enemy5Img;
int Resource::bowImg;
int Resource::magicImg;
int Resource::weaponImg;

int Resource::itemImg;

int Resource::Boss_Img;

int Resource::enemy_projectile_Img;


int Resource::treasure_Img;
int Resource::map_cave_Img;

int Resource::bgm;

int Resource::connect_player;
int Resource::leave_player;
int Resource::work_dirt;

int Resource::get_treasure;
int Resource::change_weapon;

int Resource::attack_sword;
int Resource::magic_fire;
int Resource::attack_special;

//画像読み込み
void Resource::Load()
{
	playerImg = LoadGraph("image\\player32.png");//プレイヤー
	effectImg = LoadGraph("image\\effect02.png");//エフェクト
	enemy5Img = LoadGraph("image\\enemy5.png");//雑魚敵
	
	weaponImg = LoadGraph("image\\weapon_image.png");//武器画像
	magicImg = LoadGraph("image\\Projectile_Magic.png");//魔法の画像
	bowImg = LoadGraph("image\\Projectile_Bow.png");//矢の画像

	itemImg = LoadGraph("image\\item.png");//アイテム画像

	Boss_Img = LoadGraph("image\\Boss_1_King.png");//ボス画像
	enemy_projectile_Img = LoadGraph("image\\Enemy_Bullet.png");//敵の画像

	treasure_Img     = LoadGraph("image\\TreasureItem.png");//お宝画像
	map_cave_Img     = LoadGraph("image\\Tile_Caves_mod.png");//マップチップ

	//bgm = LoadSoundMem("BGM\\");

	connect_player = LoadSoundMem("SE\\connect_player.mp3");
	//leave_player = LoadSoundMem("SE\\");
	//work_dirt = LoadSoundMem("SE\\");

	get_treasure = LoadSoundMem("SE\\get_treasure.mp3");
	change_weapon = LoadSoundMem("SE\\change_weapon.mp3");

	attack_sword = LoadSoundMem("SE\\attack_sword.mp3");
	magic_fire = LoadSoundMem("SE\\fire_magic.mp3");
	attack_special = LoadSoundMem("SE\\attack_special.mp3");
}
//画像削除
void Resource::Release() {
	DeleteGraph(playerImg);
	DeleteGraph(effectImg);
	DeleteGraph(enemy5Img);
	DeleteGraph(bowImg);
	DeleteGraph(magicImg);
	DeleteGraph(itemImg);
	DeleteGraph(Boss_Img);
	DeleteGraph(weaponImg);
	DeleteGraph(enemy_projectile_Img);
	DeleteGraph(treasure_Img);
	DeleteGraph(map_cave_Img);
	DeleteSoundMem(bgm);
	DeleteSoundMem(connect_player);
	DeleteSoundMem(leave_player);
	DeleteSoundMem(work_dirt);
	DeleteSoundMem(get_treasure);
	DeleteSoundMem(change_weapon);
	DeleteSoundMem(attack_sword);
	DeleteSoundMem(magic_fire);
	DeleteSoundMem(attack_special);
}