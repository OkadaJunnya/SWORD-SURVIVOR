#include "BuffManager.h"
#include "../Player/Player.h"

void BuffManager::AddBuff(std::unique_ptr<BuffBase> _buff, Player& _player)
{
	//バフの処理を呼び出す
	_buff->OnApply(_player);
	buffs.emplace_back(std::move(_buff));

	std::vector<StatusModifier> mods;
	//数値バフを収集する
	CollectModifiers(mods);

	//ステータスの計算を行う
	_player.StatusCalc(mods);
}

void BuffManager::OnAttack(Player& _player)
{
	for (auto& b : buffs)
	{
		//バフの処理を呼び出す
		b->OnAttack(_player);
	}
}

void BuffManager::OnDamaged(Player& _player)
{
	for (auto& b : buffs)
	{
		//バフの処理を呼び出す
		b->OnDamaged(_player);
	}
}

void BuffManager::OnUpdate(Player& _player)
{
	for (auto& b : buffs)
	{
		//バフの処理を呼び出す
		b->OnUpdate(_player);
	}
}

void BuffManager::CollectModifiers(std::vector<StatusModifier>& _out)
{
	for (auto& b : buffs)
	{
		//数値バフを集める
		b->GetModifiers(_out);
	}
}
