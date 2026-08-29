#include "EffectManager.h"
#include <EffekseerForDXLib.h>
#include "../CoreType/Time.h"
#include "../GameMain/Game.h"

const float step = 1.0f / FPS;

EffectManager::EffectManager()
{
}

void EffectManager::Update()
{
	for (auto& effect : effectObjects)
	{
		//生存フラグがfalseなら次のオブジェクトに
		if (!effect.isAlive)
		{
			continue;
		}

		//追従するエフェクトなら
		if (effect.ownerTransform != nullptr)
		{
			//オーナートランスフォームから位置を取得
			const VECTOR pos = effect.ownerTransform->GetPosition();

			//位置を指定する
			SetPosPlayingEffekseer3DEffect(effect.playHandle, pos.x, pos.y, pos.z);
		}
		//再生が終了したなら
		if (IsEffekseer3DEffectPlaying(effect.playHandle) != 0)
		{
			//ループフラグがtrueなら
			if (effect.isLoop)
			{
				VECTOR pos = effect.position;
				if (effect.ownerTransform != nullptr)
				{
					pos = effect.ownerTransform->GetPosition();
				}

				//同じエフェクトを再生
				effect.playHandle = PlayEffekseer3DEffect(effect.effectHandle);

				//位置、回転、スケールを設定
				SetPosPlayingEffekseer3DEffect(effect.playHandle, pos.x, pos.y, pos.z);
				SetRotationPlayingEffekseer3DEffect(effect.playHandle,
					effect.rotation.x, effect.rotation.y, effect.rotation.z);
				SetScalePlayingEffekseer3DEffect(effect.playHandle,
					effect.scale.x, effect.scale.y, effect.scale.z);
			}
			else
			{
				effect.isAlive = false;
			}
		}
	}

	currentTime += Time::GetDeltaTime();

	//エフェクトの更新処理を一定時間で行う
	while (currentTime >= step)
	{
		UpdateEffekseer3D();
		currentTime -= step;
	}

	//エフェクトの削除
	effectObjects.erase(std::remove_if(effectObjects.begin(), effectObjects.end(),
		[](const EffectObject& effect)
		{
			return !effect.isAlive;
		}), effectObjects.end());
}

void EffectManager::Draw()
{
	//エフェクトの描画
	DrawEffekseer3D();
}

int EffectManager::Play(const int _handle, const VECTOR _pos, const bool _isLoop)
{
	EffectObject effect;

	//IDを代入
	effect.effectID = currentID;

	//指定したエフェクトハンドルを代入
	effect.effectHandle = _handle;
	//再生ハンドルを代入
	effect.playHandle = PlayEffekseer3DEffect(effect.effectHandle);

	//位置を指定する
	effect.position = _pos;
	SetPosPlayingEffekseer3DEffect(effect.playHandle, effect.position.x, effect.position.y, effect.position.z);

	effect.isLoop = _isLoop;

	//オブジェクト群に渡す
	effectObjects.emplace_back(effect);

	//IDを増やす
	currentID++;

	//IDを返す
	return effect.effectID;
}

int EffectManager::PlayFollow(const int _handle, Transform* _transform, const bool _isLoop)
{
	EffectObject effect;

	//IDを代入
	effect.effectID = currentID;

	//指定したエフェクトハンドルを代入
	effect.effectHandle = _handle;
	//再生ハンドルを代入
	effect.playHandle = PlayEffekseer3DEffect(effect.effectHandle);

	//オーナートランスフォームを代入
	effect.ownerTransform = _transform;

	//オーナーの座標を取得する
	const VECTOR pos = effect.ownerTransform->GetPosition();

	//位置を指定する
	SetPosPlayingEffekseer3DEffect(effect.playHandle, pos.x, pos.y, pos.z);

	effect.isLoop = _isLoop;

	//オブジェクト群に渡す
	effectObjects.emplace_back(effect);

	//IDを増やす
	currentID++;

	//IDを返す
	return effect.effectID;
}

void EffectManager::SetPosition(const int _effectID, const VECTOR _pos)
{
	for (auto& effect : effectObjects)
	{
		//IDが一致したなら
		if (effect.effectID == _effectID)
		{
			//位置を指定する
			effect.position = _pos;
			SetPosPlayingEffekseer3DEffect(effect.playHandle,
				effect.position.x, effect.position.y, effect.position.z);
			break;
		}
	}
}

void EffectManager::SetRotation(const int _effectID, const VECTOR _rot)
{
	for (auto& effect : effectObjects)
	{
		//IDが一致したなら
		if (effect.effectID == _effectID)
		{
			//回転を指定する
			effect.rotation = _rot;
			SetRotationPlayingEffekseer3DEffect(effect.playHandle,
				effect.rotation.x, effect.rotation.y, effect.rotation.z);
			break;
		}
	}
}

void EffectManager::SetScale(const int _effectID, const VECTOR _scale)
{
	for (auto& effect : effectObjects)
	{
		//IDが一致したなら
		if (effect.effectID == _effectID)
		{
			//スケールを指定する
			effect.scale = _scale;
			SetScalePlayingEffekseer3DEffect(effect.playHandle,
				effect.scale.x, effect.scale.y, effect.scale.z);
			break;
		}
	}
}

void EffectManager::Stop(const int _effectID)
{
	for (auto& effect : effectObjects)
	{
		//IDが一致したなら
		if (effect.effectID == _effectID)
		{
			//エフェクトを止める
			StopEffekseer3DEffect(effect.playHandle);
			effect.isAlive = false;
			break;
		}
	}
}

void EffectManager::ClearAllEffects()
{
	//全てのエフェクトを止める
	for (auto& effect : effectObjects)
	{
		StopEffekseer3DEffect(effect.playHandle);
	}
	//IDをリセット
	currentID = 0;

	effectObjects.clear();
}
