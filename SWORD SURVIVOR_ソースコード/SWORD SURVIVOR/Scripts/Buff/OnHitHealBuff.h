#pragma once
#include "BuffBase.h"

class OnHitHealBuff : public BuffBase
{
public:
	OnHitHealBuff(const int _healHP);

	void OnAttack(Player& _player) override;

private:
	//HP‰ñ•œ—Ê
	int healHP = 1;
};