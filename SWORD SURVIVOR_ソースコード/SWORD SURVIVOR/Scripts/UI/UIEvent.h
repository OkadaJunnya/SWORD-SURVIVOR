#pragma once

enum class UIEventType
{
	ButtonDown,
	ButtonUp,
	Click,
	HoverEnter,
	HoverExit,
	HoverMove,
};

struct UIEvent
{
	UIEvent(const UIEventType _type, const int _posX, const int _posY) :type(_type), posX(_posX), posY(_posY) {}

	//イベントのタイプ
	UIEventType type;
	//イベントの発生座標X
	int posX = 0;
	//イベントの発生座標Y
	int posY = 0;
};