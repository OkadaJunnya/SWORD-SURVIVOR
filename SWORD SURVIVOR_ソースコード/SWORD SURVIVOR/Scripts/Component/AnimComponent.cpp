#include "AnimComponent.h"
#include "DxLib.h"

AnimComponent::AnimComponent(const int _modelHandle)
{
	modelHandle = _modelHandle;
	animHandle = modelHandle;
}

void AnimComponent::Update(const float _gameSpeed)
{
	//ブレンドレートが1を超えていないなら
	if (blendRate < 1.0f)
	{
		//ブレンドレートを増加する
		blendRate += 0.1f * _gameSpeed;

		//ブレンドレートが1を超えたなら
		if (blendRate > 1.0f)
		{
			//ブレンドレートを1にする
			blendRate = 1.0f;
		}
	}

	//アニメーション番号1にアニメーションがついていれば再生
	if (animAttachIndex1 != -1)
	{
		//アニメーションの現在の時間を増やす
		animNowTime1 += animSpeed * _gameSpeed;

		//アニメーションの現在の時間が総再生時間を超えた場合、時間をリセット
		if (animNowTime1 >= animTotalTime1)
		{
			//ループフラグがtrueなら
			if (isLoop)
			{
				//再生時間を0にする
				animNowTime1 = 0.0f;
			}
			else
			{
				//ループフラグがtrueでないならアニメーション終了時の状態にする
				animNowTime1 = animTotalTime1;
			}
		}

		//アニメーションを反映
		MV1SetAttachAnimTime(modelHandle, animAttachIndex1, animNowTime1);

		//アニメーションのブレンド率を反映
		MV1SetAttachAnimBlendRate(modelHandle, animAttachIndex1, blendRate);
	}

	//アニメーション番号2にアニメーションがついていれば再生
	if (animAttachIndex2 != -1)
	{
		//アニメーションの現在の時間を増やす
		animNowTime2 += animSpeed * _gameSpeed;

		//アニメーションの現在の時間が総再生時間を超えた場合、時間をリセット
		if (animNowTime2 >= animTotalTime2)
		{
			//ループフラグがtrueなら
			if (isLoop)
			{
				//再生時間を0にする
				animNowTime2 = 0.0f;
			}
			else
			{
				//ループフラグがtrueでないならアニメーション終了時の状態にする
				animNowTime2 = animTotalTime2;
			}
		}

		//アニメーションを反映
		MV1SetAttachAnimTime(modelHandle, animAttachIndex2, animNowTime2);

		//アニメーションのブレンド率を反映
		MV1SetAttachAnimBlendRate(modelHandle, animAttachIndex2, 1.0f - blendRate);
	}
}

void AnimComponent::PlayAnim(const int _animIndex, const float _animSpeed, int _animHandle, const bool _isAnimOverwrite)
{
	if (_animHandle == -1)
	{
		//入力がなかったのでモデルハンドルの値を代入
		_animHandle = modelHandle;
	}

	//上書きをしないなら
	if (!_isAnimOverwrite)
	{
		//現在再生中(アニメーション番号1)のアニメーションと同じアニメーションなら
		if (_animIndex == animNowIndex && _animHandle == animHandle)
		{
			//以降の処理を行わない
			return;
		}
	}

	//アニメーションハンドルを変更
	animHandle = _animHandle;

	//アニメーション番号を変更
	animNowIndex = _animIndex;

	//アニメーション番号2にアニメーションがついているなら
	if (animAttachIndex2 != -1)
	{
		//アニメーションをデタッチする
		MV1DetachAnim(modelHandle, animAttachIndex2);
		animAttachIndex2 = -1;
	}

	//アニメーションの描画速度を指定
	animSpeed = _animSpeed;

	//アニメーション番号2に現在再生中(アニメーション番号1)のアニメーションを渡す
	animAttachIndex2 = animAttachIndex1;
	animNowTime2 = animNowTime1;
	animTotalTime2 = animTotalTime1;

	//アニメーション番号1に新たなアニメーションをつける
	animAttachIndex1 = MV1AttachAnim(modelHandle, animNowIndex, animHandle, FALSE);
	animNowTime1 = 0.0f;

	//アニメーションの総再生時間を取得
	animTotalTime1 = MV1GetAttachAnimTotalTime(modelHandle, animAttachIndex1);

	//アニメーションのブレンド率を指定(アニメーション番号2にアニメーションがついていないならブレンドを行わない)
	blendRate = animAttachIndex2 == -1 ? 1.0f : 0.0f;
}
