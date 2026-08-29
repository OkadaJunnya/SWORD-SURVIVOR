#pragma once
#include "../UI/UIEvent.h"
#include "../Input/InputState.h"
#include <vector>

class UIEventSystem
{
public:
	UIEventSystem(){}

	//更新処理
	void Update(InputState& _input);

	//イベントを取得する関数
	std::vector<UIEvent>& GetEvent() { return events; }

private:
	//発生したイベント群
	std::vector<UIEvent> events;
};