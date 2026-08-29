#include "EnemyFactory.h"
#include "Enemy_Golem.h"
#include "Enemy_Mutant.h"
#include "../GameMain/Game.h"

EnemyFactory::EnemyFactory(Game& _game, GameContext& _context)
	:game(_game), context(_context)
{
}

std::unique_ptr<Enemy> EnemyFactory::Create(const EnemyType _type)
{
	std::unique_ptr<Enemy> enemy = nullptr;

	//タイプに応じて生成する敵を選ぶ
	switch (_type)
	{
	case EnemyType::Golem:
		enemy = std::make_unique<Enemy_Golem>(game, context);
		break;
	case EnemyType::Mutant:
		enemy = std::make_unique<Enemy_Mutant>(game, context);
		break;
	}
	return enemy;
}
