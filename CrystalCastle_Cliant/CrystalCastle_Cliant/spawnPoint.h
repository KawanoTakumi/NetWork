#pragma once
#include "objBase.h"

class CSpawnPoint : public BaseVector
{
public:
	CSpawnPoint(Point, int,int, CMap*);

	int Action(const ObjList&, ObjList&);
	void Draw();

};