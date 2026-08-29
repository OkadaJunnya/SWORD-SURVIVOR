#include "PlayerState_Move.h"
#include "Player.h"
#include "../Manager/InputManager.h"

PlayerState_Move::PlayerState_Move(Player* _owner, GameContext& _context, const std::string& _command)
	:PlayerState(_owner, _context, _command)
{
	//オーナーのコンポーネントを取得
	moveComp = owner->GetComponent<MoveComponent>();
	animComp = owner->GetComponent<AnimComponent>();
}

void PlayerState_Move::UpdateState(const float _gameSpeed)
{
	//移動するかを判定する変数
	bool isMove = false;
	//回転する角度
	float radian = 0.0f;
	//回転するスピード
	float rotateSpeed = 0.0f;
	//移動速度
	float moveSpeed = 0.0f;
	//移動ベクトル
	VECTOR moveVec = VGet(0.0f, 0.0f, 0.0f);

	//カメラトランスフォームを取得
	auto cameraTransform = owner->GetCameraTransform();

	//X軸の移動を取得
	moveVec = VAdd(moveVec, VScale(cameraTransform->GetForward(), 
		owner->GetInput().Get(Action::MoveX).value));

	//Z軸の移動を取得
	moveVec = VAdd(moveVec, VScale(cameraTransform->GetRight(),
		owner->GetInput().Get(Action::MoveZ).value));

	//移動ベクトルの絶対値が0.1より大きければ
	if (fabs(moveVec.x) > 0.1f || fabs(moveVec.z) > 0.1f)
	{
		//移動の処理を行う
		isMove = true;
		//移動速度を代入
		moveSpeed = owner->GetMoveSpeed();
	}

	//移動するなら
	if (isMove)
	{
		//移動ベクトルの正規化
		VECTOR moveNormVec = VNorm(moveVec);

		//ベクトルから角度を求める
		radian = atan2(-moveNormVec.z, moveNormVec.x);

		//回転速度を代入
		rotateSpeed = owner->GetRotateSpeed();

		//Runアクションが押されているなら
		if (owner->GetInput().Get(Action::Run).pressed)
		{
			//ランパワーをかける
			moveSpeed *= owner->GetRunPower();

			//走りアニメーション再生
			animComp->PlayAnim(0, owner->GetAnimSpeed(), owner->GetAnimHandle(Player::Animation::Run));
		}
		else
		{
			//歩きアニメーション再生
			animComp->PlayAnim(0, owner->GetAnimSpeed(), owner->GetAnimHandle(Player::Animation::Walk));
		}

		//移動ベクトルを正規化した値に移動速度を掛けた値にする
		moveVec = VScale(moveNormVec, moveSpeed);
	}
	else
	{
		//待機アニメーション再生
		animComp->PlayAnim(0, owner->GetAnimSpeed());
	}

	//移動ベクトルを渡す
	moveComp->SetMove(moveVec);

	//回転速度と角度を渡す
	moveComp->SetRotate(rotateSpeed, radian, VGet(0.0f, 1.0f, 0.0f));
	
	if (owner->GetInput().Get(Action::Attack).triggered)
	{
		//StateをAttackに変更し、Slashコマンドを渡す
		owner->RequestChangeState(Player::State::Attack, "Slash");
	}
	if (owner->GetInput().Get(Action::Dodge).triggered)
	{
		//StateをDodgeに変更
		owner->RequestChangeState(Player::State::Dodge);
	}
}
