#pragma once
#include "../Manager/CollisionManager.h"
#include "../Manager/EffectManager.h"
#include "../Manager/ResorceManager.h"
#include "../Manager/InputManager.h"
#include "../Manager/UIManager.h"
#include "../Manager/SoundManager.h"
#include "../Manager/GameStateManager.h"
#include "../System/PhysicsSystem.h"

class GameContext
{
public:
	GameContext(){}

	//リソースマネージャーを指定する関数
	void SetResorceManager(ResorceManager* _resorceManager)
	{
		resorceManager = _resorceManager;
	}
	//当たり判定マネージャーを指定する関数
	void SetCollisionManager(CollisionManager* _collisionManager)
	{
		collisionManager = _collisionManager;
	}
	//エフェクトマネージャーを指定する関数
	void SetEffectManager(EffectManager* _effectManager)
	{
		effectManager = _effectManager;
	}
	//入力マネージャーを指定する関数
	void SetInputManager(InputManager* _inputManager)
	{
		inputManager = _inputManager;
	}
	//UIマネージャーを指定する関数
	void SetUIManager(UIManager* _uiManager)
	{
		uiManager = _uiManager;
	}
	//サウンドマネージャーを指定する関数
	void SetSoundManager(SoundManager* _soundManager)
	{
		soundManager = _soundManager;
	}
	//Stateマネージャーを指定する関数
	void SetStateManager(GameStateManager* _stateManager)
	{
		stateManager = _stateManager;
	}
	//物理システムを指定する関数
	void SetPhysicsSystem(PhysicsSystem* _physicsSystem)
	{
		physicsSystem = _physicsSystem;
	}

	//リソースマネージャーのポインタを返す関数
	ResorceManager* GetResorceManager() const { return resorceManager; }
	//当たり判定マネージャーのポインタを返す関数
	CollisionManager* GetCollisionManager() const { return collisionManager; }
	//エフェクトマネージャーのポインタを返す関数
	EffectManager* GetEffectManager() const { return effectManager; }
	//入力マネージャーのポインタを返す関数
	InputManager* GetInputManager() const { return inputManager; }
	//UIマネージャーのポインタを返す関数
	UIManager* GetUIManager() const { return uiManager; }
	//サウンドマネージャーのポインタを返す関数
	SoundManager* GetSoundManager() const { return soundManager; }
	//Stateマネージャーのポインタを返す関数
	GameStateManager* GetStateManager() const { return stateManager; }
	//物理システムのポインタを返す関数
	PhysicsSystem* GetPhysicsSystem() const { return physicsSystem; }

private:
	//リソースマネージャーのポインタ
	ResorceManager* resorceManager = nullptr;
	//当たり判定マネージャーのポインタ
	CollisionManager* collisionManager = nullptr;
	//エフェクトマネージャーのポインタ
	EffectManager* effectManager = nullptr;
	//入力マネージャーのポインタ
	InputManager* inputManager = nullptr;
	//UIマネージャーのポインタ
	UIManager* uiManager = nullptr;
	//サウンドマネージャーのポインタ
	SoundManager* soundManager = nullptr;
	//Stateマネージャーのポインタ
	GameStateManager* stateManager = nullptr;
	//物理システムのポインタ
	PhysicsSystem* physicsSystem = nullptr;
};