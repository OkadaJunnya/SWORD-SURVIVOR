#pragma once
#include <iostream>

class Time
{
public:
	//更新処理
	static void Update(const float _gameSpeed);

	//経過した時間を取得
	static float GetDeltaTime() { return deltaTime; }
	//総経過時間を取得
	static float GetTotalTime() { return totalTime; }

private:
	//経過した時間
	static float deltaTime;
	//総経過時間
	static float totalTime;
};