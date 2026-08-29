#include "FpsControll.h"

FpsControll::FpsControll()
{
	//時間を事前に取得
	beforeTime = GetNowHiPerformanceCount();
}

float FpsControll::Update()
{
	//現在の時間を取得
	nowTime = GetNowHiPerformanceCount();

	//前回の時間からの経過時間を秒に変換する
	deltaTime = (nowTime - beforeTime) / 1000000.0f;

	//今回の時間を保存
	beforeTime = nowTime;

	//Gameに経過時間を返す
	return deltaTime;
}