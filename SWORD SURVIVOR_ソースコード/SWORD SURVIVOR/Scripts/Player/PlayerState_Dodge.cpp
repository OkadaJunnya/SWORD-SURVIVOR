#include "PlayerState_Dodge.h"
#include "Player.h"

PlayerState_Dodge::PlayerState_Dodge(Player* _owner, GameContext& _context, const std::string& _command)
	:PlayerState(_owner, _context, _command)
{
	//オーナーのコンポーネントを取得
	moveComp = owner->GetComponent<MoveComponent>();
	animComp = owner->GetComponent<AnimComponent>();

	//回避アニメーションを再生
	animComp->PlayAnim(0, owner->GetAnimSpeed(), owner->GetAnimHandle(Player::Animation::Roll));
}

void PlayerState_Dodge::UpdateState(const float _gameSpeed)
{
	//アニメーションの再生率を取得
	float animPercent = animComp->GetAnimTime1() / animComp->GetAnimTotalTime1();

	forwardVec = owner->GetTransform().GetForward();

	//移動開始パーセントを超えたら
	if (animPercent >= moveStartPercent && !isMoveStop)
	{
		//移動を開始する
		moveComp->SetMove(VScale(forwardVec, dodgeSpeed));
	}

	//終了パーセントを超えたら
	if (animPercent >= dodgeEndPercent)
	{
		//StateをMoveに変更
		owner->RequestChangeState(Player::State::Move);
	}
	//判定を消すパーセントを超えたら
	else if (animPercent >= colliderErasePercent && !isColliderErase)
	{
		//判定を行わない
		owner->SetDodge(true);
		isColliderErase = true;
	}
	//判定が戻るパーセントを超えたら
	else if (animPercent >= colliderCanHitPercent && !isColliderCanHit)
	{
		//判定を行う
		owner->SetDodge(false);
		isColliderCanHit = true;
	}
	//移動停止パーセントを超えたら
	else if (animPercent >= moveStopPercent && !isMoveStop)
	{
		//移動を止める
		moveComp->StopMove();
		isMoveStop = true;
	}
}
