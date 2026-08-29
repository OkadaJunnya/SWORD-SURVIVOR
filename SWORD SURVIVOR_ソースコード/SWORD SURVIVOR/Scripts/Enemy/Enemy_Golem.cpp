#include "Enemy_Golem.h"
#include "EnemyAttack.h"
#include "../Component/OBBComponent.h"
#include "../Component/RendererComponent.h"
#include "../Component/AttackComponent.h"
#include "../Component/HPComponent.h"
#include "../Component/ShadowComponent.h"
#include "../CoreType/Time.h"
#include <random>

// 乱数生成器の初期化
std::random_device golem_rd;  // 非決定的な乱数生成器
std::mt19937 golem_gen(golem_rd());  // メルセンヌ・ツイスタ法による乱数生成器

Enemy_Golem::Enemy_Golem(Game& _game, GameContext& _context)
	:context(_context)
{
	//モデルをリソースマネージャーから取得
	modelHandle = context.GetResorceManager()->GetModel(ModelID::Enemy_Golem);
	//モデルのスケールを変更
	MV1SetScale(modelHandle, VGet(1.5f, 1.5f, 1.5f));

	//コンポーネントの追加を行う
	AddComponent<OBBComponent>(*context.GetCollisionManager(), *this, VGet(0.0f, 80.0f, 0.0f),
		VGet(65.0f, 80.0f, 80.0f), ColliderTag::Enemy);
	AddComponent<HPComponent>(hp);
	AddComponent<RendererComponent>(modelHandle, transform);
	animComp = &AddComponent<AnimComponent>(modelHandle);
	moveComp = &AddComponent<MoveComponent>(transform);
	AddComponent<RigidbodyComponent>(transform);
	AddComponent<ShadowComponent>(*context.GetPhysicsSystem(), transform, GetComponent<OBBComponent>(),
		context.GetResorceManager()->GetImage(ImageID::Shadow), 65.0f);

	//数値の設定
	hp = 30;
	moveSpeed = 3.5f;
	attackPower = 5.0f;

	//モデルのフレーム取得
	int frame = MV1SearchFrame(modelHandle, "Golem");
	MATRIX mat = MV1GetFrameLocalMatrix(modelHandle, frame);

	//モデルの向きを修正
	MV1SetFrameUserLocalMatrix(modelHandle, frame, mat);

	//攻撃判定オブジェクトを生成
	auto enemyAttack = std::make_unique<EnemyAttack>(*this, *context.GetCollisionManager(),
		VGet(0.0f, 0.0f, 0.0f), VGet(40.0f, 40.0f, 40.0f), "Be_3");
	//ターゲットセンサーを生成
	auto enemyTargetSensor = std::make_unique<EnemyTargetSensor>(transform, *context.GetCollisionManager(),
		VGet(0.0f, 80.0f, 0.0f), VGet(600.0f, 80.0f, 600.0f));
	//ターゲットセンサーの対象設定
	enemyTargetSensor->SetTargetTag(ColliderTag::Player);

	attack = enemyAttack.get();
	targetSensor = enemyTargetSensor.get();

	//ゲームにオブジェクトを追加
	_game.RequestAddObject(std::move(enemyAttack));
	_game.RequestAddObject(std::move(enemyTargetSensor));
}

Enemy_Golem::~Enemy_Golem()
{
	//攻撃判定オブジェクトが存在しているなら
	if (attack != nullptr && attack->GetAlive() == true)
	{
		//攻撃判定オブジェクトを削除
		attack->SetDestroy(true);
	}

	//ターゲットセンサーが存在しているなら
	if (targetSensor != nullptr && targetSensor->GetAlive() == true)
	{
		//ターゲットセンサーを削除
		targetSensor->SetDestroy(true);
	}
}

void Enemy_Golem::UpdateObject(const float _gameSpeed)
{
	//ターゲットセンサーにトランスフォームがセットされているなら
	if (targetSensor->GetTargetTransform() != nullptr && !isChase)
	{
		//Chase状態に切り替える
		currentState = State::Chase;
		//ターゲットトランスフォームを取得
		targetTransform = targetSensor->GetTargetTransform();
		isChase = true;
		//追跡移動を行う
		isChaseMove = true;
	}

	//HPが0以下なら
	if (hp <= 0)
	{
		//状態をDeadに変更
		currentState = State::Dead;
	}

	//状態に応じて更新処理を行う
	switch (currentState)
	{
		case State::Idle:
			UpdateIdleState(_gameSpeed);
			break;
		case State::Move:
			UpdateMoveState(_gameSpeed);
			break;
		case State::Chase:
			UpdateChaseState(_gameSpeed);
			break;
		case State::Attack:
			UpdateAttackState(_gameSpeed);
			break;
		case State::Damaged:
			UpdateDamagedState(_gameSpeed);
			break;
		case State::Dead:
			UpdateDeadState(_gameSpeed);
			break;
	}
}

void Enemy_Golem::UpdateIdleState(const float _gameSpeed)
{
	//移動を止める
	moveComp->StopMove();

	//待機アニメーション再生
	animComp->PlayAnim(0, animSpeed);

	currentIdleTime += Time::GetDeltaTime();

	//移動状態に変更する時間を超えたら
	if (currentIdleTime >= changeMoveTime)
	{
		std::uniform_real_distribution<float> randomRot(-DX_PI_F, DX_PI_F);

		//ランダムな方向に向きを変える
		moveComp->SetRotate(rotateSpeed, randomRot(golem_gen), VGet(0.0f, 1.0f, 0.0f));

		//Move状態に切り替える
		currentState = State::Move;

		//時間をリセット
		currentIdleTime = 0.0f;
	}
}

void Enemy_Golem::UpdateMoveState(const float _gameSpeed)
{
	//移動アニメーション再生
	animComp->PlayAnim(2, animSpeed);

	//前方に進み続ける
	moveComp->SetMove(VScale(transform.GetForward(), moveSpeed));

	currentMoveTime += Time::GetDeltaTime();

	//待機状態に変更する時間を超えたら
	if (currentMoveTime >= changeIdleTime)
	{
		//移動を止める
		moveComp->StopMove();

		//Idle状態に切り替える
		currentState = State::Idle;

		//時間をリセット
		currentMoveTime = 0.0f;
	}
}

void Enemy_Golem::UpdateChaseState(const float _gameSpeed)
{
	//ターゲットトランスフォームがnullなら
	if (targetTransform == nullptr)
	{
		isChase = false;
		//Idle状態に切り替える
		currentState = State::Idle;

		//以降の処理を行わない
		return;
	}

	attackCount += Time::GetDeltaTime();

	//ターゲットとの距離ベクトルを取得
	VECTOR targetDistance = VSub(targetTransform->GetPosition(), GetPosition());

	//ターゲットの方向を取得
	VECTOR targetDirect = VNorm(targetDistance);

	//ベクトルから角度を求める
	float radian = atan2(-targetDirect.z, targetDirect.x);

	//ベクトルを距離に変換
	float distance = VSize(targetDistance);

	//距離が追跡移動を終了する距離を上回ったら
	if (distance >= chaseEndDistance)
	{
		//追跡終了距離を超えたらIdle状態に切り替える
		moveComp->StopMove();
		currentState = State::Idle;
	}
	//距離が追跡移動を止める距離を下回ったら
	else if (distance <= chaseMoveStopDistance)
	{
		//追跡移動を行わない
		isChaseMove = false;
	}
	//距離が追跡移動を再開する距離を上回ったら
	else if(distance >= chaseMoveReStartDistance)
	{
		//追跡移動を行う
		isChaseMove = true;
	}

	if (isChaseMove)
	{
		//ターゲットの方向に進む
		VECTOR moveVec = VScale(targetDirect, moveSpeed);

		//移動と回転を指定
		moveComp->SetMove(moveVec);
		moveComp->SetRotate(rotateSpeed, radian, VGet(0.0f, 1.0f, 0.0f));

		//移動アニメーション再生
		animComp->PlayAnim(2, animSpeed);
	}
	else
	{
		//移動を止める
		moveComp->StopMove();
		moveComp->SetRotate(rotateSpeed, radian, VGet(0.0f, 1.0f, 0.0f));

		//待機アニメーション再生
		animComp->PlayAnim(0, animSpeed);

		//一定時間経過で攻撃する
		if (attackCount >= attackRecoveryTime)
		{
			moveComp->StopMove();
			currentState = State::Attack;
			attackCount = 0.0f;
		}
	}
}

void Enemy_Golem::UpdateAttackState(const float _gameSpeed)
{
	//攻撃アニメーション再生
	animComp->PlayAnim(3, animSpeed / 3.5f);

	//アニメーションの再生率を取得
	float animPercent = animComp->GetAnimTime1() / animComp->GetAnimTotalTime1();

	//終了パーセントを超えたら
	if (animPercent >= attackEndPercent)
	{
		if (isChase)
		{
			//追跡中ならChase状態に切り替える
			currentState = State::Chase;
		}
		else
		{
			//追跡中でないならIdle状態に切り替える
			currentState = State::Idle;
		}
		isAttackColliderStart = false;
		isAttackColliderEnd = false;
		isSoundPlay = false;
	}
	//判定開始パーセントを超えたら
	else if (animPercent >= attackColliderStartPercent && !isAttackColliderStart)
	{
		//攻撃の判定を行う
		attack->SetCanHit(true);
		isAttackColliderStart = true;
	}
	//判定終了パーセントを超えたら
	else if (animPercent >= attackColliderEndPercent && !isAttackColliderEnd)
	{
		//攻撃の判定を行わない
		attack->SetCanHit(false);
		isAttackColliderEnd = true;
	}
	//サウンド再生パーセントを超えたら
	else if (animPercent >= soundPercent && !isSoundPlay)
	{
		//SEを再生
		context.GetSoundManager()->PlaySE(context.GetResorceManager()->GetSound(soundID));
		isSoundPlay = true;
	}
}

void Enemy_Golem::UpdateDamagedState(const float _gameSpeed)
{
	//被弾アニメーション再生
	animComp->PlayAnim(5, animSpeed);

	//アニメーションの再生率を取得
	float animPercent = animComp->GetAnimTime1() / animComp->GetAnimTotalTime1();

	if (animPercent >= damagedEndPercent)
	{
		if (isChase)
		{
			//追跡中ならChase状態に切り替える
			currentState = State::Chase;
		}
		else
		{
			//追跡中でないならIdle状態に切り替える
			currentState = State::Idle;
		}
	}
}

void Enemy_Golem::UpdateDeadState(const float _gameSpeed)
{
	//攻撃判定をなくす
	attack->SetCanHit(false);

	//死亡アニメーションをループせずに再生
	animComp->SetAnimLoop(false);
	animComp->PlayAnim(6, animSpeed / 3.0f);
	//アニメーションの再生率を取得
	float animPercent = animComp->GetAnimTime1() / animComp->GetAnimTotalTime1();

	//削除パーセント
	float destroyPercent = 0.9f;
	//削除パーセントを超えたら
	if (animPercent >= destroyPercent)
	{
		//自身を削除
		isDestroy = true;
	}
}

void Enemy_Golem::OnTriggerEnter(OBBComponent& _other)
{
	auto attackComp = _other.GetOwner().GetComponent<AttackComponent>();

	//ヒットしたオブジェクトがアタックコンポーネントを所有し、HPが0より多いかつ、ヒットした判定のタグがPlayerAttackなら
	if (attackComp != nullptr && hp > 0 && _other.GetTag() == ColliderTag::PlayerAttack)
	{
		//移動を止める
		moveComp->StopMove();
		//被弾処理
		GetComponent<HPComponent>()->TakeDamage((int)attackComp->GetAttackPower());

		auto effectManager = context.GetEffectManager();
		//ヒットした攻撃と自身のモデルの中心あたりの座標2つを取り、中心となる位置に被弾エフェクトを再生
		int hitEffectID = effectManager->Play(context.GetResorceManager()->GetEffect(EffectID::Hit),
			VScale(VAdd(VAdd(GetPosition(), VGet(0.0f, 80.0f, 0.0f)),
				_other.GetOwner().GetPosition()), 0.5f));
		//エフェクトのスケールを指定
		effectManager->SetScale(hitEffectID, VGet(23.0f, 23.0f, 23.0f));
		//エフェクトの回転を指定
		effectManager->SetRotation(hitEffectID, QuaternionToVector(GetRotation()));

		//攻撃状態でないなら
		if (currentState != State::Attack)
		{
			//被弾状態に変更
			currentState = State::Damaged;
		}
	}
}
