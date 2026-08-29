#include "PhysicsSystem.h"
#include "../CoreType/GameObject.h"

PhysicsSystem::PhysicsSystem()
{

}

void PhysicsSystem::Update(CollisionManager& _collisionManager)
{
	//collisionManagerから判定の接触情報を取得する
    for (auto& contact : _collisionManager.GetContacts())
    {
		if (!contact.a || !contact.b)
		{
			continue;
		}

		//接触情報から押し出しと速度変化を行う
        ResolvePosition(contact);
		ResolveVelocity(contact);
    }

	collisionManager = &_collisionManager;
}

RaycastHit PhysicsSystem::Raycast(Ray& _ray, RaycastParams _params)
{
	//結果
	RaycastHit result;

	//距離が一番低い値(初期値はparamsの最大距離)
	float closestDis = _params.maxDistance;

	//当たり判定マネージャーが存在しないなら
	if (!collisionManager)
	{
		//空の結果を返す
		return result;
	}

	for (auto obb : collisionManager->GetOBBs())
	{
		//paramsで指定されている判定を行わないcolliderをとばす
		if ((_params.ignoreTrigger && obb->GetTrigger()) || _params.ignoreOBB == obb
			|| (_params.tagMask.Contains(obb->GetTag())))
		{
			continue;
		}

		float dis;
		if (RaycastOBB(_ray, *obb, _params.maxDistance, dis))
		{
			//距離が一番低い値を下回ったなら
			if (dis < closestDis)
			{
				closestDis = dis;

				//結果に数値を代入
				result.hit = true;
				result.dis = dis;
				result.position = VAdd(_ray.origin, VScale(_ray.dir, dis));
				result.hitOBB = obb;
			}
		}
	}

	return result;
}

void PhysicsSystem::ResolvePosition(const CollisionInfo& _contact)
{
	auto a = _contact.a;
	auto b = _contact.b;

	//両方のトリガーがfalseかつ両方のstaticフラグがtrueでないなら押し出し処理を行う
	if ((!a->GetTrigger() && !b->GetTrigger()) && !(a->GetStatic() && b->GetStatic()))
	{
		//押し出すベクトル
		VECTOR addPos = VScale(_contact.axis, _contact.penetration);

		if (a->GetStatic())
		{
			//aのStaticフラグがtrueならbのみ押し出す
			b->GetOwner().AddPosition(VScale(addPos, 1.0f));
		}
		else if (b->GetStatic())
		{
			//bのStaticフラグがtrueならaのみ押し出す
			a->GetOwner().AddPosition(VScale(addPos, -1.0f));
		}
		else
		{
			//両方を押し出す
			a->GetOwner().AddPosition(VScale(addPos, -0.5f));
			b->GetOwner().AddPosition(VScale(addPos, 0.5f));
		}
	}
}

void PhysicsSystem::ResolveVelocity(const CollisionInfo& _contact)
{
	auto a = _contact.a->GetOwner().GetComponent<RigidbodyComponent>();
	auto b = _contact.b->GetOwner().GetComponent<RigidbodyComponent>();

	if (a)
	{
		//bのトリガーフラグがfalseなら
		if (!_contact.b->GetTrigger())
		{
			//押し出しによる速度計算を行う
			ResolveVelocity(a, VScale(_contact.axis, -1.0f));
			//押し出しによる摩擦計算を行う
			ApplyFriction(a, VScale(_contact.axis, -1.0f));
		}
	}

	if (b)
	{
		//aのトリガーフラグがfalseなら
		if (!_contact.a->GetTrigger())
		{
			//押し出しによる速度計算を行う
			ResolveVelocity(b, _contact.axis);
			//押し出しによる摩擦計算を行う
			ApplyFriction(b, _contact.axis);
		}
	}
}

void PhysicsSystem::ResolveVelocity(RigidbodyComponent* _rigidbody, const VECTOR _axis)
{
	//速度が押し出す軸とどれだけ向きが近しいか
	float v = VDot(_rigidbody->GetVelocity(), _axis);

	if (v < 0.0f)
	{
		//向きが逆方向ならその分だけ速度を減らす
		_rigidbody->AddVelocity(VScale(VScale(_axis, v), -1.0f));
	}
}

void PhysicsSystem::ApplyFriction(RigidbodyComponent* _rigidbody, const VECTOR _axis)
{
	//押し出す軸がY軸と並行の状態から遠いなら
	if (_axis.y > 0.5f)
	{
		VECTOR v = _rigidbody->GetVelocity();

		//押し出す値
		VECTOR vAxis = VScale(_axis, VDot(v, _axis));

		//滑る値
		VECTOR vt = VSub(v, vAxis);

		//摩擦
		float friction = 0.8f;

		//摩擦と滑りによる速度変化を指定する
		_rigidbody->SetVelocity(VAdd(vAxis, VScale(vt, (1.0f - friction))));

		//滑る値が低いなら
		if (VSize(vt) < 0.01f)
		{
			v = _rigidbody->GetVelocity();

			//xとz方向の滑りをなくす
			v.x = 0.0f;
			v.z = 0.0f;
			_rigidbody->SetVelocity(v);
		}
	}
}
