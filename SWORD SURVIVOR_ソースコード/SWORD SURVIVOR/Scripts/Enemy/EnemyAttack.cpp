#include "EnemyAttack.h"
#include "Enemy.h"
#include "../Component/AttackComponent.h"

EnemyAttack::EnemyAttack(Enemy& _owner, CollisionManager& _collisionManager, const VECTOR _center,
	const VECTOR _size, const std::string& _frameName)
	:owner(_owner)
{
	//コンポーネントの追加を行う
	obb = &AddComponent<OBBComponent>(_collisionManager, *this, _center, _size, ColliderTag::EnemyAttack,
		true);
	AddComponent<AttackComponent>(owner.GetAttackPower());

	//ヒット可能変数を指定
	obb->SetCanHit(canHit);

	//攻撃判定フレームを取得
	attackFrame = MV1SearchFrame(owner.GetModelHandle(), _frameName.c_str());
}

void EnemyAttack::UpdateObject(const float _gameSpeed)
{
	//フレームから座標を取得し自身の座標を変更する
	SetPosition(MV1GetFramePosition(owner.GetModelHandle(), attackFrame));
	//フレームから行列を取得し自身の回転を変更する
	SetRotation(MatrixToQuaternion(MV1GetFrameLocalWorldMatrix(owner.GetModelHandle(), attackFrame)));
}

void EnemyAttack::SetCanHit(const bool _canHit)
{
	canHit = _canHit;
	//OBBのヒット可能変数も変更する
	obb->SetCanHit(_canHit);
}

