#include "UIEventSystem.h"
#include "DxLib.h"

void UIEventSystem::Update(InputState& _input)
{
	events.clear();

	int mousePosX = _input.GetMousePosX();
	int mousePosY = _input.GetMousePosY();

	//ボタンを押したなら
	if (_input.IsMouseTriggerd(MOUSE_INPUT_LEFT))
	{
		//ボタンを押したというイベントを座標とともに渡す
		events.emplace_back(UIEventType::ButtonDown, mousePosX, mousePosY);
	}

	//ボタンを離したなら
	if (_input.IsMouseReleased(MOUSE_INPUT_LEFT))
	{
		//ボタンを離したというイベントを座標とともに渡す
		events.emplace_back(UIEventType::ButtonUp, mousePosX, mousePosY);
		//クリックを行ったというイベントを座標とともに渡す
		events.emplace_back(UIEventType::Click, mousePosX, mousePosY);
	}

	//UIを選択するマウスの座標の移動をイベントして渡す
	events.emplace_back(UIEventType::HoverMove, mousePosX, mousePosY);
}