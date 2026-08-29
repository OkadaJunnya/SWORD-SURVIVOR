#pragma once
#include "ChoiceBuffDatas.h"
#include <memory>

class ChoiceBuffGenerator
{
public:
	ChoiceBuffGenerator();

	//バフ選択データを生成する関数
	std::vector<ChoiceData> GenerateChoices(Player& _player, const int _count);

private:
	//バフデータ群
	std::unique_ptr<ChoiceBuffDatas> choiceBuffDatas;
};