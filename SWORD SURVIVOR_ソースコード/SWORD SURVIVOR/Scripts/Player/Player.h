#pragma once
#include "PlayerState.h"
#include "PlayerStatus.h"
#include "StatusCalculator.h"
#include "../CoreType/GameObject.h"
#include "../GameMain/Game.h"
#include "../GameMain/GameContext.h"
#include "../Manager/ResorceManager.h"
#include "../Manager/SoundManager.h"
#include "../Input/InputMap.h"
#include <memory>
#include <string>
#include <unordered_map>

class PlayerAttack;

class Player : public GameObject
{
public:
	Player(Game& _game, GameContext& _context, PlayerStatus& _status, InputMap& _inputMap);
	~Player();

	enum class State
	{
		Move,
		Attack,
		Damaged,
		Dodge,
		Dead,
	};

	enum class Animation
	{
		Walk,
		Run,
		Slash1,
		Slash2,
		Slash3,
		Roll,
		Damage,
		Dead,
	};

	//ステータスの計算を行う関数
	void StatusCalc(const std::vector<StatusModifier>& _mods);

	//指定したStateに変更する関数
	void RequestChangeState(const State _playerState, const std::string& _command = "");

	//指定したアニメーションハンドルを取得する関数
	int GetAnimHandle(const Animation _anim);

	//カメラトランスフォームをセットする関数
	void SetCameraTransform(Transform* _transform) { cameraTransform = _transform; }
	//カメラトランスフォームを取得する関数
	Transform* GetCameraTransform() const { return cameraTransform; }

	//移動速度を取得する関数
	float GetMoveSpeed() const { return status.moveSpeed; }
	//ランパワーを取得する関数
	float GetRunPower() const { return status.runPower; }
	//回転速度を取得する関数
	float GetRotateSpeed() const { return status.rotateSpeed; }
	//アニメーション速度を取得する関数
	float GetAnimSpeed() const { return status.animSpeed; }
	//攻撃力を取得する関数
	float GetAttackPower() const { return status.attackPower; }
	//攻撃速度を取得する関数
	float GetAttackSpeed() const { return status.attackSpeed; }

	//回避中かを指定する関数
	void SetDodge(const bool _isDodge) { isDodge = _isDodge; }
	
	//ステータスの参照を取得する関数
	PlayerStatus& GetStatus() const { return status; }
	//攻撃判定オブジェクトのポインタを取得する関数
	PlayerAttack* GetAttack() const { return attack; }
	//インプットマップの参照を取得する関数
	InputMap& GetInput() const { return inputMap; }

private:
	//アニメーションハンドルリスト
	std::unordered_map<Animation, int> animHandles;

	//回避中なのかを判定する変数
	bool isDodge = false;

	//変更を予約しているかを判定する変数
	bool hasRequestChangeState = false;

	//コンテキストの参照
	GameContext& context;

	//現在の状態
	State playerState = State::Move;
	//次の状態
	State nextState = State::Move;
	//次の状態に渡すコマンド
	std::string nextStateCommand = "";
	//現在の状態クラス
	std::unique_ptr<PlayerState> currentState = nullptr;

	//ステータスの参照
	PlayerStatus& status;
	//インプットマップの参照
	InputMap& inputMap;

	//攻撃クラスのポインタ
	PlayerAttack* attack = nullptr;

	//カメラトランスフォームのポインタ
	Transform* cameraTransform = nullptr;

	void UpdateObject(const float _gameSpeed) override;

	//次の状態を保持しているかを調べる関数
	void CheckNextState();
	//状態を変更する関数
	void ChangeState();

	void OnTriggerEnter(OBBComponent& _other) override;
};