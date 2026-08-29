#pragma once
#include "Component.h"

class AttackComponent : public Component
{
public:
	AttackComponent(const float _attackPower)
	{
		firstAttackPower = _attackPower;
		attackPower = firstAttackPower;
	}

	//UŒ‚—Í‚ğæ“¾‚·‚éŠÖ”
	float GetAttackPower() const { return (attackPower + addPower) * attackRate; }
	//UŒ‚—Í‚ğ•ÏX‚·‚éŠÖ”
	void ChangeAttackPower(const float _changePower) { attackPower = _changePower; }
	//UŒ‚”{—¦‚ğw’è‚·‚éŠÖ”
	void SetAttackRate(const float _attackRate) { attackRate = _attackRate; }
	//UŒ‚—Í‚ğ‰Šú’l‚ÉƒŠƒZƒbƒg‚·‚éŠÖ”
	void ResetAttackPower() { attackPower = firstAttackPower; }

private:
	//UŒ‚—Í
	float attackPower = 0.0f;
	//’Ç‰Á’l
	float addPower = 0.0f;
	//UŒ‚”{—¦
	float attackRate = 1.0f;
	//UŒ‚—Í‚Ì‰Šú’l
	float firstAttackPower = 0.0f;
};