#pragma once
#include "Component.h"

class HPComponent : public Component
{
public:
	HPComponent(int& _hp)
		:hp(_hp){}

	//ダメージを受ける関数
	void TakeDamage(const int _damage) { hp -= _damage; }

	//HPを返す関数
	int GetHP() const { return (int)hp; }

private:
	//HPの参照
	int& hp;
};