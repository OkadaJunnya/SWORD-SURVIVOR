#include "ChoiceBuffDatas.h"

ChoiceBuffDatas::ChoiceBuffDatas()
{
	//攻撃力UPバフデータ
	auto attackUpBuff = std::make_unique<AddBuffEffect>([]()
		{
			//実際にプレイヤーに追加するバフ
			auto buff = std::make_unique<ModifierBuff>(StatusModifier{ StatusType::Attack,
				ModifierType::Multiply, 1.1f });
			return buff;
		});
	//選択バフ
	ChoiceData attackUpChoice = { "攻撃力上昇" , "攻撃力が10%UP", std::move(attackUpBuff) };
	datas.emplace_back(std::move(attackUpChoice));

	//最大HPUPバフ
	auto maxHPUpBuff = std::make_unique<AddBuffEffect>([]()
		{
			//実際にプレイヤーに追加するバフ
			auto buff = std::make_unique<ModifierBuff>(StatusModifier{ StatusType::MaxHP,
				ModifierType::Add, 3 });
			return buff;
		});
	//選択バフ
	ChoiceData maxHPUpChoice = { "最大HP上昇" , "最大HPが3UP", std::move(maxHPUpBuff) };
	datas.emplace_back(std::move(maxHPUpChoice));

	//移動速度UPバフ
	auto moveSpeedUpBuff = std::make_unique<AddBuffEffect>([]()
		{
			//実際にプレイヤーに追加するバフ
			auto buff = std::make_unique<ModifierBuff>(StatusModifier{ StatusType::MoveSpeed,
				ModifierType::Multiply, 1.1f });
			return buff;
		});
	//選択バフ
	ChoiceData moveSpeedUpChoice = { "移動速度上昇" , "移動速度が10%UP", std::move(moveSpeedUpBuff) };
	datas.emplace_back(std::move(moveSpeedUpChoice));

	//攻撃速度UPバフ
	auto attackSpeedUpBuff = std::make_unique<AddBuffEffect>([]()
		{
			//実際にプレイヤーに追加するバフ
			auto buff = std::make_unique<ModifierBuff>(StatusModifier{ StatusType::AttackSpeed,
				ModifierType::Multiply, 1.03f });
			return buff;
		});
	//選択バフ
	ChoiceData attackSpeedUpChoice = { "攻撃速度上昇" , "攻撃速度が3%UP", std::move(attackSpeedUpBuff) };
	datas.emplace_back(std::move(attackSpeedUpChoice));

	//攻撃時HP回復バフ
	auto onHitHealBuff = std::make_unique<AddBuffEffect>([]()
		{
			//実際にプレイヤーに追加するバフ
			auto buff = std::make_unique<OnHitHealBuff>(1);
			return buff;
		});
	//選択バフ
	ChoiceData onHitHealBuffChoice = { "攻撃時HP回復" , "攻撃ヒット時にHPが1回復", std::move(onHitHealBuff) };
	datas.emplace_back(std::move(onHitHealBuffChoice));
}
