#pragma once

class Scene
{
public:
	Scene(){}
	virtual ~Scene() = default;

	//XVˆ—
	virtual void Update(const float _gameSpeed) = 0;
};