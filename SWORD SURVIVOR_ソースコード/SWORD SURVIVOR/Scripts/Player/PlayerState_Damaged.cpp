#include "PlayerState_Damaged.h"
#include "Player.h"
#include "../Component/MoveComponent.h"

PlayerState_Damaged::PlayerState_Damaged(Player* _owner, GameContext& _context, const std::string& _command)
	:PlayerState(_owner, _context, _command)
{
	//移動を止める
	owner->GetComponent<MoveComponent>()->StopMove();

	//被弾アニメーション再生
	animComp = owner->GetComponent<AnimComponent>();
	animComp->PlayAnim(0, owner->GetAnimSpeed(), owner->GetAnimHandle(Player::Animation::Damage));

}

void PlayerState_Damaged::UpdateState(const float _gameSpeed)
{
	//アニメーションの再生率を取得
	float animPercent = animComp->GetAnimTime1() / animComp->GetAnimTotalTime1();

	//終了パーセントを超えたら
	if (animPercent >= damagedEndPercent)
	{
		//StateをMoveに変更
		owner->RequestChangeState(Player::State::Move);
	}
}
