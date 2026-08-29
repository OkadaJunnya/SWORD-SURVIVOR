#pragma once
#include "IChoiceEffect.h"
#include "../Buff/BuffBase.h"
#include <memory>
#include <functional>

class AddBuffEffect : public IChoiceEffect
{
public:
	AddBuffEffect(const std::function<std::unique_ptr<BuffBase>()>& _create);

	void Apply(Player& _player) override;

private:
	//バフ選択時に行われる処理
	std::function<std::unique_ptr<BuffBase>()> create;
};