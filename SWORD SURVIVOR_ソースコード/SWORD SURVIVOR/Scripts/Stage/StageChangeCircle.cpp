#include "StageChangeCircle.h"
#include "../Component/OBBComponent.h"

StageChangeCircle::StageChangeCircle(EffectManager& _effectManager, ResorceManager& _resorceManager,
	CollisionManager& _collisionManager, StageManager& _stageManager, const StageType _stageType)
	:effectManager(_effectManager), stageManager(_stageManager)
{
	//ワープサークルエフェクトを追従させる
	effectID = effectManager.PlayFollow(_resorceManager.GetEffect(EffectID::WarpCircle), &transform, true);
	//エフェクトのスケールを指定
	effectManager.SetScale(effectID, VGet(250.0f, 50.0f, 250.0f));

	stageType = _stageType;

	//コンポーネントの追加を行う
	AddComponent<OBBComponent>(_collisionManager, *this, VGet(0.0f, 100.0f, 0.0f),
		VGet(125.0f, 100.0f, 125.0f), ColliderTag::None, true);
}

StageChangeCircle::~StageChangeCircle()
{
	//エフェクトを止める
	effectManager.Stop(effectID);
}

void StageChangeCircle::UpdateObject(const float _gameSpeed)
{
}

void StageChangeCircle::OnTriggerEnter(OBBComponent& _other)
{
	//ヒットした判定のタグがプレイヤーなら
	if (_other.GetTag() == ColliderTag::Player)
	{
		//ステージを変更する
		stageManager.RequestChangeStage(stageType);
	}
}
