#pragma once
#include "../CoreType/GameObject.h"
#include "DxLib.h"

class EnemyRangedAttack : public GameObject
{
public:
	EnemyRangedAttack(CollisionManager& _collisionManager, const VECTOR _center, const VECTOR _size);

	//¶‘¶ŠÔ‚ğw’è‚·‚éŠÖ”
	void SetLifeTime(const float _lifeTime) { lifeTime = _lifeTime; }

private:
	//¶‘¶ŠÔ
	float lifeTime = 3.0f;
	//Œ»İ‚ÌŠÔ
	float currentTime = 0.0f;

	void UpdateObject(const float _gameSpeed) override;
};