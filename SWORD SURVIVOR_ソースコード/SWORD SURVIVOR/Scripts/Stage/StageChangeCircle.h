#pragma once
#include "../CoreType/GameObject.h"
#include "../Manager/EffectManager.h"
#include "../Manager/CollisionManager.h"
#include "../Manager/StageManager.h"

class StageChangeCircle : public GameObject
{
public:
	StageChangeCircle(EffectManager& _effectManager, ResorceManager& _resorceManager,
		CollisionManager& _collisionManager, StageManager& _stageManager, const StageType _stageType);
	~StageChangeCircle();

private:
	//エフェクトID
	int effectID = -1;

	//変更先のステージタイプ
	StageType stageType;

	//エフェクトマネージャーの参照
	EffectManager& effectManager;
	//ステージマネージャーの参照
	StageManager& stageManager;

	void UpdateObject(const float _gameSpeed) override;
	
	void OnTriggerEnter(OBBComponent& _other) override;
};