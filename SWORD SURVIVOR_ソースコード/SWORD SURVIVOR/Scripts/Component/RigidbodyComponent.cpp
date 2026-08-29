#include "RigidbodyComponent.h"

RigidbodyComponent::RigidbodyComponent(Transform& _transform, const bool _useGravity)
	:transform(_transform)
{
    priority = 1;

	useGravity = _useGravity;
}

void RigidbodyComponent::Update(const float _gameSpeed)
{
    //重力計算を行うなら
    if (useGravity) 
    {
        //重力をgameSpeed分、速度に加える
        velocity.y += gravity  * _gameSpeed;
    }

    //速度を座標に加える
    transform.AddPosition(VScale(velocity, _gameSpeed));
}
