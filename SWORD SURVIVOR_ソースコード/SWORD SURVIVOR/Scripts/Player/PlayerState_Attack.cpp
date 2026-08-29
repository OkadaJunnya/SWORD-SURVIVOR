#include "PlayerState_Attack.h"
#include "PlayerAttack_Sword.h"
#include "Player.h"
#include "../Manager/InputManager.h"

PlayerState_Attack::PlayerState_Attack(Player* _player, GameContext& _context, const std::string& _command)
	:PlayerState(_player, _context, _command)
{
	//オーナーのコンポーネントを取得
	animComp = owner->GetComponent<AnimComponent>();
	moveComp = owner->GetComponent<MoveComponent>();

	if (_command == "Slash")
	{
		//移動を止める
		owner->GetComponent<MoveComponent>()->StopMove();
		//攻撃判定オブジェクトを取得
		currentAttack = owner->GetAttack();

		//攻撃判定オブジェクトのコンポーネントを取得
		attackComp = currentAttack->GetComponent<AttackComponent>();

		if (attackComp == nullptr)
		{
			//攻撃判定オブジェクトにアタックコンポーネントを追加
			attackComp = &currentAttack->AddComponent<AttackComponent>(owner->GetAttackPower());
		}

		//値の設定
		Attack slashAttack{ Attack{ Player::Animation::Slash1, 1.0f, 1.15f, 0.4f, 0.5f, 0.6f, 0.8f,
			SoundID::Sword, 0.3f} };
		//nowAttackの配列に加える
		nowAttack.emplace_back(slashAttack);
		//値の設定
		slashAttack = Attack{ Player::Animation::Slash2, 2.0f, 1.2f, 0.45f, 0.6f, 0.6f, 0.8f,
			SoundID::Sword, 0.4f };
		//nowAttackの配列に加える
		nowAttack.emplace_back(slashAttack);
		//値の設定
		slashAttack = Attack{ Player::Animation::Slash3, 3.0f, 1.2f, 0.35f, 0.45f, 0.6f, 0.75f,
			SoundID::Sword, 0.35f };
		//nowAttackの配列に加える
		nowAttack.emplace_back(slashAttack);

		canAttackingRotate = true;

		//アタックコンポーネントの攻撃力をオーナーの攻撃力に合わせる
		attackComp->ChangeAttackPower(owner->GetAttackPower());
		//アタックコンポーネントに倍率を加える
		attackComp->SetAttackRate(nowAttack[attackNum].attackRate);
		//攻撃1のアニメーション再生
		animComp->PlayAnim(0, owner->GetAttackSpeed() * nowAttack[attackNum].animPercent,
			owner->GetAnimHandle(nowAttack[attackNum].animation));
	}
}

PlayerState_Attack::~PlayerState_Attack()
{
	//攻撃判定オブジェクトが存在しているなら
	if (currentAttack != nullptr && currentAttack->GetAlive() == true)
	{
		//ヒット可能変数を指定
		currentAttack->SetCanHit(false);
	}
}

void PlayerState_Attack::UpdateState(const float _gameSpeed)
{
	//アニメーションの再生率を取得
	float animPercent = animComp->GetAnimTime1() / animComp->GetAnimTotalTime1();

	//アタックコンポーネントの攻撃力をオーナーの攻撃力に合わせる
	attackComp->ChangeAttackPower(owner->GetAttackPower());

	//次の攻撃可能パーセントを超え、CheckNextAttack関数がtrueなら
	if (animPercent >= nowAttack[attackNum].nextAttackCanPercent && CheckNextAttack())
	{
		//攻撃カウントを増やす
		attackNum++;

		//ヒットを行わない
		currentAttack->SetCanHit(false);

		//次の攻撃アニメーション再生
		animComp->PlayAnim(0, owner->GetAttackSpeed() * nowAttack[attackNum].animPercent,
			owner->GetAnimHandle(nowAttack[attackNum].animation));
		animPercent = 0.0f;

		//アタックコンポーネントに倍率を加える
		attackComp->SetAttackRate(nowAttack[attackNum].attackRate);
		if (canAttackingRotate)
		{
			//回転を可能にする
			RotateOwner();
		}
	}
	//終了パーセントを超えたら
	else if (animPercent >= nowAttack[attackNum].endPercent)
	{
		//StateをMoveに変更
		owner->RequestChangeState(Player::State::Move);
	}
	//判定開始パーセントを超えたら
	else if (animPercent >= nowAttack[attackNum].collisionStartPercent && !nowAttack[attackNum].isCollisionStart)
	{
		//ヒットを行う
		currentAttack->SetCanHit(true);
		nowAttack[attackNum].isCollisionStart = true;
	}
	//判定終了パーセントを超えたら
	else if (animPercent >= nowAttack[attackNum].colliderEndPercent && !nowAttack[attackNum].isCollisionEnd)
	{
		//ヒットを行わない
		currentAttack->SetCanHit(false);
		nowAttack[attackNum].isCollisionEnd = true;
	}
	//サウンド再生パーセントを超えたら
	else if (animPercent >= nowAttack[attackNum].soundPercent && !nowAttack[attackNum].isSoundPlay)
	{
		//SEを再生
		context.GetSoundManager()->PlaySE(context.GetResorceManager()->GetSound(nowAttack[attackNum].soundID));
		nowAttack[attackNum].isSoundPlay = true;
	}
}

bool PlayerState_Attack::CheckNextAttack()
{
	//攻撃アクションが押されたかつ、次の攻撃が存在するなら
	if (owner->GetInput().Get(Action::Attack).triggered && nowAttack.size() > attackNum + 1)
	{
		//trueを返す
		return true;
	}
	return false;
}

void PlayerState_Attack::RotateOwner()
{
	//カメラトランスフォームを取得
	auto cameraTransform = owner->GetCameraTransform();
	//回転ベクトル
	VECTOR rotVec = VGet(0.0f, 0.0f, 0.0f);

	//X軸の入力値を取得
	rotVec = VAdd(rotVec, VScale(cameraTransform->GetForward(),
		owner->GetInput().Get(Action::MoveX).value));

	//Z軸の入力値を取得
	rotVec = VAdd(rotVec, VScale(cameraTransform->GetRight(),
		owner->GetInput().Get(Action::MoveZ).value));

	//回転ベクトルの絶対値が0.1を超えるなら
	if (fabs(rotVec.x) > 0.1f || fabs(rotVec.z) > 0.1f)
	{
		//回転ベクトルの正規化
		VECTOR rotNormVec = VNorm(rotVec);

		//ベクトルから角度を求める
		float radian = atan2(-rotNormVec.z, rotNormVec.x);

		//回転速度と角度を渡す
		moveComp->SetRotate(owner->GetRotateSpeed(), radian, VGet(0.0f, 1.0f, 0.0f));
	}
}
