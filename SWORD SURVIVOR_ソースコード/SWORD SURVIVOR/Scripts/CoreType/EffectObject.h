#pragma once
#include "DxLib.h"
#include "../CoreType/Transform.h"

struct EffectObject
{
	//ID
	int effectID = -1;
	//再生ハンドル
	int playHandle = -1;
	//エフェクトハンドル
	int effectHandle = -1;

	//位置
	VECTOR position = VGet(0.0f, 0.0f, 0.0f);
	//回転
	VECTOR rotation = VGet(0.0f, 0.0f, 0.0f);
	//スケール
	VECTOR scale = VGet(1.0f, 1.0f, 1.0f);

	//ループフラグ
	bool isLoop = false;
	//生存フラグ
	bool isAlive = true;

	//オーナーのトランスフォームのポインタ
	Transform* ownerTransform = nullptr;
};