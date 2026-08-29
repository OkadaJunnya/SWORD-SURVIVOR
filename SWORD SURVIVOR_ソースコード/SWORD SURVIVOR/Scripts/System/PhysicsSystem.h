#pragma once
#include "../Component/RigidbodyComponent.h"
#include "../Manager/CollisionManager.h"
#include "../CoreType/Ray.h"
#include <vector>

class PhysicsSystem
{
public:
	PhysicsSystem();

	//更新処理
	void Update(CollisionManager& _collisionManager);

	//Rayの判定を行う関数
	RaycastHit Raycast(Ray& _ray, RaycastParams _params);

private:	
	//当たり判定マネージャーのポインタ
	CollisionManager* collisionManager = nullptr;

	//押し出し処理を行う関数
	void ResolvePosition(const CollisionInfo& _contact);
	//押し出しによる速度の変化処理を行う関数
	void ResolveVelocity(const CollisionInfo& _contact);
	//押し出しによる速度変化の計算を行う関数
	void ResolveVelocity(RigidbodyComponent* _rigidbody, const VECTOR _axis);
	//摩擦による速度計算を行う関数
	void ApplyFriction(RigidbodyComponent* _rigidbody, const VECTOR _axis);
};