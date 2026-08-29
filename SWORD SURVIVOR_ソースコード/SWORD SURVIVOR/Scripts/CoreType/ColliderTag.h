#pragma once
#include <cstdint>
#include <initializer_list>

enum class ColliderTag : uint8_t
{
	None,
	Player,
	PlayerAttack,
	Enemy,
	EnemyAttack,
	Stage,
	Max,
};

class ColliderTagMask
{
public:
	//マスクにタグ追加
    void Add(const std::initializer_list<ColliderTag> _tags)
	{
		for (auto l : _tags)
		{
			bits |= ToBit(l);
		}
	}

	//渡されたタグが含まれているかを調べる関数
    bool Contains(const ColliderTag _tag)
    {
        return bits & ToBit(_tag);
    }

private:
	//判定を行う変数
	uint32_t bits = 0;
	
	uint32_t ToBit(const ColliderTag _tag)
	{
		return 1u << static_cast<uint32_t>(_tag);
	}
};