#pragma once
#include "GameObject.h"

class EmptyObject : public GameObject
{
public:
	EmptyObject(){}

private:
	void UpdateObject(const float _gameSpeed) override{}
};