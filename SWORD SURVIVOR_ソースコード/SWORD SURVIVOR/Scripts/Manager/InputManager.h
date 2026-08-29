#pragma once
#include "../Input/InputState.h"

class InputManager
{
public:
	InputManager(){}

	//更新処理
	void Update();

	//InputStateを取得する関数
	InputState& GetState() { return state; }

private:
	//インプット状態
	InputState state;
};