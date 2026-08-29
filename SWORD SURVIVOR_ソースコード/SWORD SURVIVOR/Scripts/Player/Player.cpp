#include "Player.h"
#include "PlayerAttack_Sword.h"
#include "PlayerState_Move.h"
#include "PlayerState_Attack.h"
#include "PlayerState_Dodge.h"
#include "PlayerState_Damaged.h"
#include "PlayerState_Dead.h"
#include "../CoreType/Quaternion.h"
#include "../CoreType/Ray.h"
#include "../Camera/Camera.h"
#include "../Component/RendererComponent.h"
#include "../Component/AnimComponent.h"
#include "../Component/MoveComponent.h"
#include "../Component/AttackComponent.h"
#include "../Component/HPComponent.h"
#include "../Component/OBBComponent.h"
#include "../Component/RigidbodyComponent.h"
#include "../Component/ShadowComponent.h"
#include "../Manager/BuffManager.h"

Player::Player(Game& _game, GameContext& _context, PlayerStatus& _status, InputMap& _inputMap)
	:context(_context), status(_status), inputMap(_inputMap)
{
	auto resorceManager = context.GetResorceManager();
	//モデルをリソースマネージャーから取得
	modelHandle = resorceManager->GetModel(ModelID::Player);

	//アニメーションをリソースマネージャーから取得
	animHandles[Animation::Walk] = resorceManager->GetModel(ModelID::Player_WalkAnim);
	animHandles[Animation::Run] = resorceManager->GetModel(ModelID::Player_RunAnim);
	animHandles[Animation::Slash1] = resorceManager->GetModel(ModelID::Player_Slash1Anim);
	animHandles[Animation::Slash2] = resorceManager->GetModel(ModelID::Player_Slash2Anim);
	animHandles[Animation::Slash3] = resorceManager->GetModel(ModelID::Player_Slash3Anim);
	animHandles[Animation::Roll] = resorceManager->GetModel(ModelID::Player_RollAnim);
	animHandles[Animation::Damage] = resorceManager->GetModel(ModelID::Player_DamagedAnim);
	animHandles[Animation::Dead] = resorceManager->GetModel(ModelID::Player_DeadAnim);

	//コンポーネントの追加を行う
	AddComponent<RendererComponent>(modelHandle, transform);
	AddComponent<AnimComponent>(modelHandle);
	AddComponent<MoveComponent>(transform);
	AddComponent<OBBComponent>(*context.GetCollisionManager(), *this, VGet(5.0f, 77.0f, -5.0f), VGet(40.0f, 77.0f, 32.0f),
		ColliderTag::Player);
	AddComponent<HPComponent>(status.hp);
	AddComponent<RigidbodyComponent>(transform);
	AddComponent<ShadowComponent>(*context.GetPhysicsSystem(), transform, GetComponent<OBBComponent>(),
		resorceManager->GetImage(ImageID::Shadow), 60.0f);

	//攻撃判定オブジェクトを生成
	auto playerAttack_Sword = std::make_unique<PlayerAttack_Sword>(*this, context, VGet(52.0f, 0.0f, 0.0f),
		VGet(37.0f, 20.0f, 40.0f));
	playerAttack_Sword->SetCanHit(false);

	attack = playerAttack_Sword.get();

	_game.RequestAddObject(std::move(playerAttack_Sword));

	//状態をMoveに変更
	currentState = std::make_unique<PlayerState_Move>(this, context, "");

	rendererLayer = RenderLayer::Character;
}

Player::~Player()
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

	//攻撃判定オブジェクトが存在しているなら
	if (attack != nullptr && attack->GetAlive() == true)
	{
		//攻撃判定オブジェクト削除
		attack->SetDestroy(true);
	}
}

void Player::UpdateObject(const float _gameSpeed)
{
	//HPが最大HPを超えたら
	if (status.hp > status.maxHP)
	{
		//最大HPを超えないようにする
		status.hp = status.maxHP;
	}
	//HPが0以下なら
	if (status.hp <= 0)
	{
		//状態をDeadに変更
		RequestChangeState(State::Dead);
	}

	//バフの更新処理を呼び出す
	status.buffManager.OnUpdate(*this);

	CheckNextState();

	//現在の状態の更新処理を行う
	currentState->UpdateState(_gameSpeed);

	CheckNextState();
}

void Player::StatusCalc(const std::vector<StatusModifier>& _mods)
{
	//HPの割合を保持する
	float hpRatio = (float)status.hp / (float)status.maxHP;

	//最大HPの計算
	status.maxHP = (int)StatusCalculator((float)status.baseMaxHP, StatusType::MaxHP, _mods);
	//攻撃力の計算
	status.attackPower = StatusCalculator(status.baseAttackPower, StatusType::Attack, _mods);
	//移動速度の計算
	status.moveSpeed = StatusCalculator(status.baseMoveSpeed, StatusType::MoveSpeed, _mods);
	//攻撃速度の計算
	status.attackSpeed = StatusCalculator(status.baseAttackSpeed, StatusType::AttackSpeed, _mods);

	//最大HPに割合を掛ける
	status.hp = (int)(status.maxHP * hpRatio);
}

void Player::RequestChangeState(const State _playerState, const std::string& _command)
{
	//次の状態を所有
	hasRequestChangeState = true;

	//タイプとコマンドを保持
	nextState = _playerState;
	nextStateCommand = _command;
}

int Player::GetAnimHandle(const Animation _anim)
{
	return animHandles[_anim];
}

void Player::CheckNextState()
{
	//次の状態を所有しているなら
	if (hasRequestChangeState)
	{
		//状態変更
		ChangeState();
		hasRequestChangeState = false;
	}
}

void Player::ChangeState()
{
	playerState = nextState;

	//タイプに応じて状態を切り替える
	switch (playerState)
	{
	case State::Move:
		currentState.reset(new PlayerState_Move(this, context, nextStateCommand));
		break;
	case State::Attack:
		currentState.reset(new PlayerState_Attack(this, context, nextStateCommand));
		break;
	case State::Dodge:
		currentState.reset(new PlayerState_Dodge(this, context, nextStateCommand));
		break;
	case State::Damaged:
		currentState.reset(new PlayerState_Damaged(this, context, nextStateCommand));
		break;
	case State::Dead:
		currentState.reset(new PlayerState_Dead(this, context, nextStateCommand));
		break;
	}
}

void Player::OnTriggerEnter(OBBComponent& _other)
{
	auto attackComp = _other.GetOwner().GetComponent<AttackComponent>();

	//ヒットしたオブジェクトがアタックコンポーネントを所有し、ヒットした判定のタグがEnemyAttackかつ、
	//状態が被弾、死亡、回避でないなら
	if ((attackComp != nullptr && _other.GetTag() == ColliderTag::EnemyAttack) &&
		(playerState != State::Damaged && playerState != State::Dead) && !isDodge)
	{
		//被弾処理
		GetComponent<HPComponent>()->TakeDamage((int)attackComp->GetAttackPower());

		auto effectManager = context.GetEffectManager();

		//被弾エフェクト再生
		int hitEffectID = effectManager->Play(context.GetResorceManager()->GetEffect(EffectID::Hit),
			VAdd(GetPosition(), VGet(0.0f, 100.0f, 0.0f)));

		//エフェクトのスケールを指定
		effectManager->SetScale(hitEffectID, VGet(23.0f, 23.0f, 23.0f));
		//エフェクトの回転を指定
		effectManager->SetRotation(hitEffectID, QuaternionToVector(GetRotation()));

		//バフの被弾時処理を呼び出す
		status.buffManager.OnDamaged(*this);

		//被弾状態に変更
		RequestChangeState(State::Damaged);
	}
}
