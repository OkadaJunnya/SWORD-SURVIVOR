#pragma once
#include "DxLib.h"

class FpsControll
{
public:
	FpsControll();

	//更新処理
	float Update();

private:
	//現在の時間
	LONGLONG nowTime = (LONGLONG)0.0;

	//前回の時間
	LONGLONG beforeTime;

	//経過時間(秒数)
	float deltaTime = 0.000001f;
};