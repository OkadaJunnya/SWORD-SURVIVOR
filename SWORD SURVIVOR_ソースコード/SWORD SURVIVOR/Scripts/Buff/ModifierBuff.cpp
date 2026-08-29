#include "ModifierBuff.h"

ModifierBuff::ModifierBuff(const StatusModifier _statusModifier)
	:statusModifier(_statusModifier)
{}

void ModifierBuff::GetModifiers(std::vector<StatusModifier>& _out) const
{
	//ステータス変更内容を返す
	_out.emplace_back(statusModifier);
}
