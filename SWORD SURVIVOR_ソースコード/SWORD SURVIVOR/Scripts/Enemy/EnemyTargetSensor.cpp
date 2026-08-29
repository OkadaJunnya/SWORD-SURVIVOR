#include "EnemyTargetSensor.h"

EnemyTargetSensor::EnemyTargetSensor(Transform& _ownerTransform, CollisionManager& _collisionManager,
	const VECTOR _center, const VECTOR _size)
	:ownerTransform(_ownerTransform)
{
	//座標をオーナーと合わせる
	SetPosition(ownerTransform.GetPosition());
	//コンポーネントの追加を行う
	AddComponent<OBBComponent>(_collisionManager, *this, _center, _size, ColliderTag::None, true);
}

void EnemyTargetSensor::UpdateObject(const float _gameSpeed)
{
	//座標と回転をオーナーに追従
	SetPosition(ownerTransform.GetPosition());
	SetRotation(ownerTransform.GetRotation());
}

Transform* EnemyTargetSensor::GetTargetTransform() const
{
	return targetTransform;
}

void EnemyTargetSensor::OnTriggerEnter(OBBComponent& _other)
{
	//ヒットした判定のタグがターゲットタグと一致したら
	if (_other.GetTag() == targetTag)
	{
		//トランスフォームを取得
		targetTransform = &_other.GetOwner().GetTransform();
	}
}

void EnemyTargetSensor::OnTriggerExit(OBBComponent& _other)
{
	//離れた判定のタグがターゲットタグと一致したら
	if (_other.GetTag() == targetTag)
	{
		//ターゲットトランスフォームをnullptrにする
		targetTransform = nullptr;
	}
}
