#include "StageObject.h"
#include "../Component/RendererComponent.h"

StageObject::StageObject(ResorceManager& _resorceManager, CollisionManager& _collisionManager)
{
	modelHandle = _resorceManager.GetModel(ModelID::Stage);

	AddComponent<RendererComponent>(modelHandle, transform);

	//•Ç‚Ì”»’è‚ğŒ`¬‚·‚é
	AddComponent<OBBComponent>(_collisionManager, *this, VGet(3050.0f, 500.0f, 0.0f),
		VGet(100.0f, 500.0f, 3300.0f), ColliderTag::None, false, true);
	AddComponent<OBBComponent>(_collisionManager, *this, VGet(-3115.0f, 500.0f, 0.0f),
		VGet(100.0f, 500.0f, 3300.0f), ColliderTag::None, false, true);
	AddComponent<OBBComponent>(_collisionManager, *this, VGet(0.0f, 500.0f, 3150.0f),
		VGet(3300.0f, 500.0f, 100.0f), ColliderTag::None, false, true);
	AddComponent<OBBComponent>(_collisionManager, *this, VGet(0.0f, 500.0f, -3150.0f),
		VGet(3300.0f, 500.0f, 100.0f), ColliderTag::None, false, true);
	//°‚Ì”»’è‚ğŒ`¬‚·‚é
	AddComponent<OBBComponent>(_collisionManager, *this, VGet(0.0f, -100.0f, 0.0f),
		VGet(3300.0f, 100.0f, 3300.0f), ColliderTag::None, false, true);

	rendererLayer = RenderLayer::Stage;
}

void StageObject::UpdateObject(const float _gameSpeed)
{
}
