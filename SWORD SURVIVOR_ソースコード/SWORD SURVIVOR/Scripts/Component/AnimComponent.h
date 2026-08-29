#pragma once
#include "Component.h"
#include "../CoreType/Transform.h"

class AnimComponent : public Component
{
public:
	AnimComponent(const int _modelHandle);

	void Update(const float _gameSpeed) override;

	//指定したアニメーションを再生する関数
	void PlayAnim(const int _animIndex, const float _animSpeed, int _animHandle = -1, const bool _isAnimOverwrite = false);
	//アニメーションをループするかを指定する関数
	void SetAnimLoop(const bool _loop) { isLoop = _loop; }

	//アニメーション1の再生時間を取得
	float GetAnimTime1() const { return animNowTime1; }
	//アニメーション1の総再生時間を取得
	float GetAnimTotalTime1() const { return animTotalTime1; }

private:
	//アニメーションを反映するモデルハンドル
	int modelHandle = -1;
	//アニメーションハンドル
	int animHandle = -1;

	//アニメーションアタッチ番号1(新しいアニメーション)
	int animAttachIndex1 = -1;
	//アニメーションアタッチ番号2(古いアニメーション)
	int animAttachIndex2 = -1;

	//現在再生中のアニメーションのアニメーション番号
	int animNowIndex = -1;

	//ブレンドレート
	float blendRate = 0.0f;
	//アニメーションの描画速度
	float animSpeed = 0.0f;

	//アニメーションの現在の時間1
	float animNowTime1 = 0.0f;
	//アニメーションの現在の時間2
	float animNowTime2 = 0.0f;

	//アニメーションの総再生時間1
	float animTotalTime1 = 0.0f;
	//アニメーションの総再生時間2
	float animTotalTime2 = 0.0f;

	//ループフラグ
	bool isLoop = true;
};