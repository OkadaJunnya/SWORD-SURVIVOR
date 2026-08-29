#pragma once
#include "ChoiceData.h"
#include "AddBuffEffect.h"
#include "../Buff/ModifierBuff.h"
#include "../Buff/OnHitHealBuff.h"
#include <vector>

class ChoiceBuffDatas
{
public:
	ChoiceBuffDatas();

	//バフデータを取得する関数
	std::vector<ChoiceData> GetDatas() { return std::move(datas); }

private:
	//バフデータ群
	std::vector<ChoiceData> datas;
};