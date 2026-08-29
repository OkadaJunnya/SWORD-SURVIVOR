#pragma once
#include "Binding.h"
#include "InputState.h"
#include <unordered_map>
#include <vector>

class InputMap
{
public:
	InputMap(){}

	//更新処理
	void Update(InputState& input);

	//キーを追加する関数
	void AddKey(const Action _action, const int _key);

	//2つのキー(正方向、負方向)を追加する関数
	void AddKeyAxis(const Action _action, const int _pos, const int _neg);

	//マウスボタンを追加する関数
	void AddMouseButton(const Action _action, const int _button);

	//アクションの状態を返す関数
	ActionState& Get(const Action _action);

private:
	//キーバインド群
	std::vector<KeyBinding> keyBindings;
	//キー値バインド群
	std::vector<KeyAxisBinding> keyAxisBindings;
	//マウスバインド群
	std::vector<MouseBinding> mouseBindings;

	//現在の状態
	std::unordered_map<Action, ActionState> currentStates;
	//前回の状態
	std::unordered_map<Action, ActionState> prevStates;
};