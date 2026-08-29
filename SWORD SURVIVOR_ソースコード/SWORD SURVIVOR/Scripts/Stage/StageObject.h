#pragma once
#include "../CoreType/GameObject.h"
#include "../Manager/ResorceManager.h"
#include "../Manager/CollisionManager.h"

class StageObject : public GameObject
{
public:
	StageObject(ResorceManager& _resorceManager, CollisionManager& _collisionManager);	

private:
	void UpdateObject(const float _gameSpeed) override;
};