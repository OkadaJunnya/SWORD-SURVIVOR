#include "AddBuffEffect.h"

AddBuffEffect::AddBuffEffect(const std::function<std::unique_ptr<BuffBase>()>& _create)
{
	create = _create;
}

void AddBuffEffect::Apply(Player& _player)
{
	//プレイヤーにバフ追加
	_player.GetStatus().buffManager.AddBuff(create(), _player);
}