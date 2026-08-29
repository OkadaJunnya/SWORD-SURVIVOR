#include "PlayerState_Dead.h"
#include "Player.h"
#include "../Component/MoveComponent.h"
#include "../Component/OBBComponent.h"

PlayerState_Dead::PlayerState_Dead(Player* _owner, GameContext& _context, const std::string& _command)
	:PlayerState(_owner, _context, _command)
{
	//移動を止める
	owner->GetComponent<MoveComponent>()->StopMove();

	animComp = owner->GetComponent<AnimComponent>();
	//死亡アニメーションをループせずに再生
	animComp->PlayAnim(0, owner->GetAnimSpeed() / 1.5f, owner->GetAnimHandle(Player::Animation::Dead));
	animComp->SetAnimLoop(false);
}

void PlayerState_Dead::UpdateState(const float _gameSpeed)
{
	//アニメーションの再生率を取得
	float animPercent = animComp->GetAnimTime1() / animComp->GetAnimTotalTime1();

	//削除を行うパーセントが超えたら
	if (animPercent >= destroyPercent)
	{
		owner->SetDestroy(true);
	}
}
