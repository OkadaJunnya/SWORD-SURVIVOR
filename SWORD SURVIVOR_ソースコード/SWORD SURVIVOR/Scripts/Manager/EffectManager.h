#pragma once
#include "DxLib.h"
#include "../CoreType/Quaternion.h"
#include "../CoreType/Transform.h"
#include "../CoreType/EffectObject.h"
#include <unordered_map>
#include <vector>

class EffectManager
{
public:
	EffectManager();

	//更新処理
	void Update();

	//描画処理
	void Draw();

	//指定したエフェクトを指定した座標で再生する関数
	int Play(const int _handle, const VECTOR _pos, const bool _isLoop = false);
	//指定したエフェクトをtransformに追従して再生する関数
	int PlayFollow(const int _handle, Transform* _transform, const bool _isLoop = false);

	//位置を指定する関数
	void SetPosition(const int _effectID, const VECTOR _pos);
	//回転を指定する関数
	void SetRotation(const int _effectID, const VECTOR _rot);
	//スケールを指定する関数
	void SetScale(const int _effectID, const VECTOR _scale);
	//再生を止める関数
	void Stop(const int _effectID);

	//全てのエフェクトをクリアする関数
	void ClearAllEffects();

private:
	//エフェクトオブジェクト群
	std::vector<EffectObject> effectObjects;
	//現在のエフェクトID
	int currentID = 0;

	//現在の時間
	float currentTime = 0.0f;
};