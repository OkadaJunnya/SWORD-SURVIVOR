#pragma once
#include "Scene.h"
#include "../GameMain/GameContext.h"
#include "../Manager/SceneManager.h"
#include <memory>

class Scene_Title : public Scene
{
public:
	Scene_Title(GameContext& _context, SceneManager& _sceneManager);

	void Update(const float _deltaTime) override;

private:
	//カメラの座標
	VECTOR cameraPos = VGet(400.0f, 400.0f, 0.0f);
	//カメラの注視点
	VECTOR cameraLookAtPos = VGet(0.0f, 0.0f, 0.0f);
};