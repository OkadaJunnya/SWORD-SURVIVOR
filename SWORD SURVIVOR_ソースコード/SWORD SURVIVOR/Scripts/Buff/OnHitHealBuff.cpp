#include "OnHitHealBuff.h"
#include "../Player/Player.h"

OnHitHealBuff::OnHitHealBuff(const int _healHP)
{
	healHP = _healHP;
}

void OnHitHealBuff::OnAttack(Player& _player)
{
	//HP‚ð‰ñ•œ
	_player.GetStatus().hp += healHP;
}
