#pragma once
#include "../Buff/BuffBase.h"
#include <memory>
#include <vector>

class BuffManager
{
public:
	BuffManager(){}

	//バフを追加する関数
	void AddBuff(std::unique_ptr<BuffBase> _buff, Player& _player);
	//攻撃を当てた時に処理を行う
    void OnAttack(Player& _player);
	//攻撃を受けた時に処理を行う
	void OnDamaged(Player& _player);
	//更新時に処理を行う
    void OnUpdate(Player& _player);

	//数値バフを収集する関数
	void CollectModifiers(std::vector<StatusModifier>& _out);

private:
	//バフ群
	std::vector<std::unique_ptr<BuffBase>> buffs;
};