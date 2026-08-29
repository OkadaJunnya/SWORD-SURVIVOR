#include "PlayerAttack.h"
#include "../Component/AttackComponent.h"

PlayerAttack::PlayerAttack(Player& _owner, GameContext& _context, const VECTOR _center, const VECTOR _size)
	:owner(_owner), context(_context)
{
	//コンポーネントの追加を行う
	obb = &AddComponent<OBBComponent>(*_context.GetCollisionManager(), *this, _center, _size,
		ColliderTag::PlayerAttack, true);
	AddComponent<AttackComponent>(owner.GetAttackPower());
}

void PlayerAttack::SetCanHit(const bool _hit)
{
	//OBBのヒット可能変数も変更する
	obb->SetCanHit(_hit);
}

void PlayerAttack::OnTriggerEnter(OBBComponent& _other)
{
	auto hpComponent = _other.GetOwner().GetComponent<HPComponent>();

	//ヒットした判定のタグがEnemyかつ、HPComponentが存在し、HPが0より多いなら
	if (_other.GetTag() == ColliderTag::Enemy && hpComponent != nullptr && hpComponent->GetHP() > 0)
	{
		//バフの攻撃時処理を呼び出す
		owner.GetStatus().buffManager.OnAttack(owner);
	}
}
