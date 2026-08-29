#pragma once
#include "../Player/StatusCalculator.h"
#include <string>
#include <vector>

class Player;

class BuffBase
{
public:
	virtual ~BuffBase() = default;

    //バフ追加時に処理を行う関数
    virtual void OnApply(Player& _player) {}
    //攻撃を当てた時に処理を行う関数
    virtual void OnAttack(Player& _player) {}
    //攻撃を受けた時に処理を行う関数
    virtual void OnDamaged(Player& _player) {}
    //更新時に処理を行う関数
    virtual void OnUpdate(Player& _player) {}
    //数値バフを取得する関数
    virtual void GetModifiers(std::vector<StatusModifier>& _out) const {}
};