#pragma once
#include <vector>

enum class StatusType
{
    MaxHP,
    Attack,
    MoveSpeed,
    AttackSpeed,
};

enum class ModifierType
{
    Add,
    Subtract,
    Multiply,
};

struct StatusModifier
{
    StatusModifier(const StatusType _status, const ModifierType _type, const float _value)
        :status(_status), type(_type), value(_value) {}
    //変化するステータスタイプ
    StatusType status;
    //演算タイプ
    ModifierType type;
    //値
    float value;
};

inline float StatusCalculator(const float _base, const StatusType _type, const std::vector<StatusModifier>& _mods)
{
    //プラス値
    float add = 0.0f;
    //マイナス値
    float sub = 0.0f;
    //倍率値
    float mul = 1.0f;

    for (auto& m : _mods) 
    {
        //渡されたステータスタイプと一致しないなら
        if (m.status != _type)
        {
            //次の数値変化内容に移る
            continue;
        }

        //演算タイプに応じて処理を切り替える
        switch (m.type)
        {
        case ModifierType::Add:
            add += m.value;
            break;
        case ModifierType::Subtract:
            sub -= m.value;
            break;
        case ModifierType::Multiply:
            mul *= m.value;
            break;
        }
    }

    return (_base + add - sub) * mul;
}