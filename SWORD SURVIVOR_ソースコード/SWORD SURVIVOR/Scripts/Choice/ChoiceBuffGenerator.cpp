#include "ChoiceBuffGenerator.h"
#include <random>

// 乱数生成器の初期化
std::random_device buffChoice_rd;  // 非決定的な乱数生成器
std::mt19937 buffChoice_gen(buffChoice_rd());  // メルセンヌ・ツイスタ法による乱数生成器

ChoiceBuffGenerator::ChoiceBuffGenerator()
{
}

std::vector<ChoiceData> ChoiceBuffGenerator::GenerateChoices(Player& _player, const int _count)
{
	//バフデータを生成
	choiceBuffDatas = std::make_unique<ChoiceBuffDatas>();

	//データ取得
	auto buffDatas = choiceBuffDatas->GetDatas();

	//データをシャッフルする
	std::shuffle(buffDatas.begin(), buffDatas.end(), buffChoice_gen);
	std::vector<ChoiceData> results;

	//シャフル後データの先頭からカウント分結果に追加
	for (int i = 0; i < _count; i++)
	{
		ChoiceData result = { buffDatas[i].name , buffDatas[i].description, std::move(buffDatas[i].effect) };
		results.emplace_back(std::move(result));
	}

	return results;
}
