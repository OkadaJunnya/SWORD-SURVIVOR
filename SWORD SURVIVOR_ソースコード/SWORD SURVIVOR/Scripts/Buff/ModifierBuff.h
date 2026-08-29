#pragma once
#include "BuffBase.h"

class ModifierBuff : public BuffBase 
{
public:
    ModifierBuff(const StatusModifier _statusModifier);

    void GetModifiers(std::vector<StatusModifier>& _out) const override;

private:
    //ステータス変更の内容
    StatusModifier statusModifier;
};