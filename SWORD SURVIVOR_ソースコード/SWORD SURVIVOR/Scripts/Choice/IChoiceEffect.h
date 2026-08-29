#pragma once
#include "../Player/Player.h"

class IChoiceEffect
{
public:
	virtual ~IChoiceEffect() = default;

	//‘I‘ğ‚ÉÀs‚·‚éŠÖ”
	virtual void Apply(Player& _player) = 0;
};