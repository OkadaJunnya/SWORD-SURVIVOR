#include "Enemy_Mutant.h"
#include "EnemyRangedAttack.h"
#include "../Component/OBBComponent.h"
#include "../Component/RendererComponent.h"
#include "../Component/AttackComponent.h"
#include "../Component/HPComponent.h"
#include "../Component/ShadowComponent.h"
#include "../CoreType/Time.h"
#include <random>

// 乱数生成器の初期化
std::random_device mutant_rd;  // 非決定的な乱数生成器
std::mt19937 mutant_gen(mutant_rd());  // メルセンヌ・ツイスタ法による乱数生成器

Enemy_Mutant::Enemy_Mutant(Game& _game, GameContext& _context)
	:context(_context)
{
	auto resorceManager = context.GetResorceManager();
	//モデルをリソースマネージャーから取得
	modelHandle = resorceManager->GetModel(ModelID::Enemy_Mutant);

	//アニメーションをリソースマネージャーから取得
	animHandles[Animation::Walk] = resorceManager->GetModel(ModelID::Enemy_Mutant_WalkAnim);
	animHandles[Animation::Attack1] = resorceManager->GetModel(ModelID::Enemy_Mutant_Attack1Anim);
	animHandles[Animation::Attack2] = resorceManager->GetModel(ModelID::Enemy_Mutant_Attack2Anim);
	animHandles[Animation::Attack3] = resorceManager->GetModel(ModelID::Enemy_Mutant_Attack3Anim);
	animHandles[Animation::JumpAttack] = resorceManager->GetModel(ModelID::Enemy_Mutant_JAAnim);
	animHandles[Animation::Dead] = resorceManager->GetModel(ModelID::Enemy_Mutant_DeadAnim);

	auto collisionManager = context.GetCollisionManager();

	//モデルのスケールを変更
	MV1SetScale(modelHandle, VGet(1.5f, 1.5f, 1.5f));

	//コンポーネントの追加を行う
	AddComponent<OBBComponent>(*collisionManager, *this, VGet(30.0f, 125.0f, 0.0f),
		VGet(60.0f, 125.0f, 90.0f), ColliderTag::Enemy);
	AddComponent<HPComponent>(hp);
	AddComponent<RendererComponent>(modelHandle, transform);
	animComp = &AddComponent<AnimComponent>(modelHandle);
	moveComp = &AddComponent<MoveComponent>(transform);
	AddComponent<RigidbodyComponent>(transform);
	AddComponent<ShadowComponent>(*context.GetPhysicsSystem(), transform, GetComponent<OBBComponent>(),
		context.GetResorceManager()->GetImage(ImageID::Shadow), 100.0f);

	//数値の設定
	hp = 500;
	maxHP = hp;
	moveSpeed = 3.5f;
	attackPower = 6.0f;

	//ターゲットセンサーを生成
	auto enemyTargetSensor = std::make_unique<EnemyTargetSensor>(transform, *collisionManager,
		VGet(30.0f, 125.0f, 0.0f), VGet(1200.0f, 125.0f, 1200.0f));
	//ターゲットセンサーの対象設定
	enemyTargetSensor->SetTargetTag(ColliderTag::Player);

	targetSensor = enemyTargetSensor.get();

	//左手攻撃判定オブジェクトを生成
	auto attackLeftHand = std::make_unique<EnemyAttack>(*this, *collisionManager,
		VGet(0.0f, 10.0f, -20.0f), VGet(40.0f, 65.0f, 60.0f), "mixamorig:LeftHandMiddle1");

	//右手攻撃判定オブジェクトを生成
	auto attackRightHand = std::make_unique<EnemyAttack>(*this, *collisionManager,
		VGet(0.0f, 10.0f, -20.0f), VGet(40.0f, 65.0f, 60.0f), "mixamorig:RightHandMiddle1");

	//右足攻撃判定オブジェクトを生成
	auto attackRightLeg = std::make_unique<EnemyAttack>(*this, *collisionManager,
		VGet(0.0f, 30.0f, -20.0f), VGet(40.0f, 70.0f, 60.0f), "mixamorig:RightLeg");

	//値の設定
	Attack attack{ Attack{ Animation::Attack1, attackLeftHand.get(), 3.0f, 1.0f, 0.4f, 0.65f, 0.8f,
		SoundID::MutantAttackLeftHand, 0.41f } };
	//Attackの配列に加える
	attacks.emplace_back(attack);
	//値の設定
	attack = Attack{ Animation::Attack2, attackRightHand.get(), 2.0f, 1.0f, 0.3f, 0.4f, 0.7f,
		SoundID::MutantAttackRightHand, 0.28f };
	//特別処理を追加
	attack.special = [this, &_game, collisionManager]()
		{
			//遠距離攻撃生成
			auto rangedAttack = std::make_unique<EnemyRangedAttack>(*collisionManager, VGet(-30.0f, 35.0f, 0.0f),
				VGet(100.0f, 85.0f, 90.0f));

			//位置を指定
			rangedAttack->SetPosition(VAdd(VAdd(GetPosition(), VGet(0.0f, 100.0f, 0.0f)),
				VScale(transform.GetForward(), 120.0f)));
			//回転を指定
			rangedAttack->SetRotation(GetRotation());

			//コンポーネント追加
			rangedAttack->AddComponent<MoveComponent>(rangedAttack->GetTransform()).
				SetMove(VScale(transform.GetForward(), 10.0f));
			rangedAttack->AddComponent<AttackComponent>(GetAttackPower() * 2.0f);

			//生存時間を指定
			rangedAttack->SetLifeTime(1.55f);

			auto effectManager = context.GetEffectManager();
			//エフェクトを追従させる
			int hitEffectID = effectManager->PlayFollow(context.GetResorceManager()->GetEffect(EffectID::SonicBoom),
				&rangedAttack->GetTransform());
			//エフェクトのスケールを指定
			effectManager->SetScale(hitEffectID, VGet(20.0f, 20.0f, 20.0f));
			//エフェクトの回転を指定
			effectManager->SetRotation(hitEffectID, QuaternionToVector(GetRotation()));

			//ゲームに攻撃判定オブジェクトを追加
			_game.RequestAddObject(std::move(rangedAttack));
		};
	attack.specialPercent = 0.3f;
	//Attackの配列に加える
	attacks.emplace_back(attack);
	//値の設定
	attack = Attack{ Animation::Attack3, attackRightLeg.get(), 1.5f, 1.0f, 0.25f, 0.45f, 0.65f,
		SoundID::MutantAttackRightLeg, 0.21f };
	//Attackの配列に加える
	attacks.emplace_back(attack);

	//ゲームにオブジェクトを追加
	_game.RequestAddObject(std::move(enemyTargetSensor));
	_game.RequestAddObject(std::move(attackLeftHand));
	_game.RequestAddObject(std::move(attackRightHand));
	_game.RequestAddObject(std::move(attackRightLeg));

	//待機アニメーション再生
	animComp->PlayAnim(0, animSpeed);
}

Enemy_Mutant::~Enemy_Mutant()
{
	//アニメーションハンドルを削除
	for (auto& handle : animHandles)
	{
		if (handle.second != -1)
		{
			MV1DeleteModel(handle.second);
		}
	}
	animHandles.clear();

	for (int i = 0; i < attacks.size(); i++)
	{
		//攻撃判定オブジェクトが存在しているなら
		if (attacks[i].attack != nullptr && attacks[i].attack->GetAlive() == true)
		{
			//攻撃判定オブジェクト削除
			attacks[i].attack->SetDestroy(true);
		}
	}

	//ターゲットセンサーが存在しているなら
	if (targetSensor != nullptr && targetSensor->GetAlive() == true)
	{
		//ターゲットセンサー削除
		targetSensor->SetDestroy(true);
	}
}

void Enemy_Mutant::UpdateObject(const float _gameSpeed)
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
	//HPが半分以下になったなら
	if (hp <= maxHP / 2 && !isHalfHP)
	{
		//攻撃開始最大時間が半分になる
		attackStartMaxTime /= 2.0f;
		isHalfHP = true;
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

void Enemy_Mutant::UpdateIdleState(const float _gameSpeed)
{
	//待機アニメーション再生
	animComp->PlayAnim(0, animSpeed);
}

void Enemy_Mutant::UpdateMoveState(const float _gameSpeed)
{

}

void Enemy_Mutant::UpdateChaseState(const float _gameSpeed)
{
	currentTime += Time::GetDeltaTime();

	//ターゲットとの距離ベクトルを取得
	VECTOR targetDistance = VSub(targetTransform->GetPosition(), GetPosition());

	//ターゲットの方向を取得
	VECTOR targetDirect = VNorm(targetDistance);

	//ベクトルから角度を求める
	float radian = atan2(-targetDirect.z, targetDirect.x);

	//ベクトルを距離に変換
	float distance = VSize(targetDistance);

	//1秒経過したかつ、最小時間を超えているなら
	if (currentTime - prevTime >= 1.0f && currentTime >= attackStartMinTime)
	{
		std::uniform_int_distribution<int> randomNum(1, 100);

		//攻撃を行うかを確率で判定するまたは、最大時間を超えているなら
		if (randomNum(mutant_gen) <= attackPercent || currentTime >= attackStartMaxTime)
		{
			//攻撃状態に変更
			currentState = State::Attack;

			//時間をリセット
			currentTime = 0.0f;

			//距離が遠距離攻撃を行う距離を超えたら
			if (distance >= rangedAttackDis)
			{
				//攻撃番号を遠距離攻撃の番号にする
				attackNum = 1;
			}
			else
			{
				//攻撃番号を確率で抽選する
				std::uniform_int_distribution<int> randomAttack(0, (int)attacks.size() - 1);
				attackNum = randomAttack(mutant_gen);
			}
		}

		prevTime = currentTime;		
	}
	
	//距離が追跡移動を止める距離を下回ったら
	if (distance <= chaseMoveStopDistance)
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
		//ターゲットを追跡する
		VECTOR moveVec = VScale(targetDirect, moveSpeed);

		//移動を指定
		moveComp->SetMove(moveVec);

		//移動アニメーション再生
		animComp->PlayAnim(0, animSpeed, animHandles[Animation::Walk]);
	}
	else
	{
		//移動を止める
		moveComp->StopMove();
		animComp->PlayAnim(0, animSpeed);
	}

	//回転を指定
	moveComp->SetRotate(rotateSpeed, radian, VGet(0.0f, 1.0f, 0.0f));
}

void Enemy_Mutant::UpdateAttackState(const float _gameSpeed)
{
	//アニメーションの再生率を取得
	float animPercent = animComp->GetAnimTime1() / animComp->GetAnimTotalTime1();

	//攻撃を開始していないなら
	if (!attacks[attackNum].isAttack)
	{
		moveComp->StopMove();
		//攻撃アニメーション再生
		animComp->PlayAnim(0, animSpeed * attacks[attackNum].animPercent, 
			animHandles[attacks[attackNum].animation]);
		animPercent = 0.0f;

		//アタックコンポーネントに倍率を加える
		attacks[attackNum].attack->GetComponent<AttackComponent>()
			->SetAttackRate(attacks[attackNum].attackRate);
		attacks[attackNum].isAttack = true;
	}
	//終了パーセントを超えたら
	else if (animPercent >= attacks[attackNum].endPercent)
	{
		//攻撃関連のフラグをリセット
		attacks[attackNum].attack->SetCanHit(false);
		attacks[attackNum].isAttack = false;
		attacks[attackNum].isColliderStart = false;
		attacks[attackNum].isCollisionEnd = false;
		attacks[attackNum].isSpecial = false;
		attacks[attackNum].isSoundPlay = false;
		if (isChase)
		{
			currentState = State::Chase;
		}
		else
		{
			currentState = State::Idle;
		}
	}
	//判定開始パーセントを超えたら
	else if (animPercent >= attacks[attackNum].collisionStartPercent && !attacks[attackNum].isColliderStart)
	{
		//ヒットを行う
		attacks[attackNum].attack->SetCanHit(true);
		attacks[attackNum].isColliderStart = true;
	}
	//判定終了パーセントを超えたら
	else if (animPercent >= attacks[attackNum].colliderEndPercent && !attacks[attackNum].isCollisionEnd)
	{
		//ヒットを行わない
		attacks[attackNum].attack->SetCanHit(false);
		attacks[attackNum].isCollisionEnd = true;
	}
	//特別処理パーセントを超えたら
	else if (attacks[attackNum].special && animPercent >= attacks[attackNum].specialPercent &&
		!attacks[attackNum].isSpecial)
	{
		//特別処理を行う
		attacks[attackNum].special();
		attacks[attackNum].isSpecial = true;
	}
	//サウンド再生パーセントを超えたら
	else if (animPercent >= attacks[attackNum].soundPercent && !attacks[attackNum].isSoundPlay)
	{
		//SEを再生
		context.GetSoundManager()->PlaySE(context.GetResorceManager()->GetSound(attacks[attackNum].soundID));
		attacks[attackNum].isSoundPlay = true;
	}
}

void Enemy_Mutant::UpdateDamagedState(const float _gameSpeed)
{

}

void Enemy_Mutant::UpdateDeadState(const float _gameSpeed)
{
	for (int i = 0; i < attacks.size(); i++)
	{
		if (attacks[i].attack != nullptr && attacks[i].attack->GetAlive() == true)
		{
			//攻撃判定をなくす
			attacks[i].attack->SetCanHit(false);
		}
	}

	//死亡アニメーションをループせずに再生
	animComp->SetAnimLoop(false);
	animComp->PlayAnim(0, animSpeed, animHandles[Animation::Dead]);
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

void Enemy_Mutant::OnTriggerEnter(OBBComponent& _other)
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
			VScale(VAdd(VAdd(GetPosition(), VGet(0.0f, 150.0f, 0.0f)), 
				_other.GetOwner().GetPosition()), 0.5f));

		//エフェクトのスケールを指定
		effectManager->SetScale(hitEffectID, VGet(23.0f, 23.0f, 23.0f));
		//エフェクトの回転を指定
		effectManager->SetRotation(hitEffectID, QuaternionToVector(GetRotation()));
	}
}
