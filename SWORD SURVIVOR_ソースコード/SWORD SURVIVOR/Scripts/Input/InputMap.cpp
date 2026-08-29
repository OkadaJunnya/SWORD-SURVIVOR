#include "InputMap.h"

void InputMap::Update(InputState& _input)
{
	prevStates = currentStates;
	currentStates.clear();

	//キーバインドの処理
	for (auto& b : keyBindings)
	{
		//今回のキーの状態
		bool now = _input.IsKeyPressed(b.key);
		//前回のアクションの状態
		bool prev = prevStates[b.action].pressed;

		ActionState s;
		
		//アクションに変数を代入
		s.pressed = now;
		s.triggered = now && !prev;
		s.released = !now && prev;

		currentStates[b.action] = s;
	}

	//マウスバインドの処理
	for (auto& b : mouseBindings)
	{
		//今回のマウスボタンの状態
		bool now = _input.IsMousePressed(b.button);
		//前回のアクションの状態
		bool prev = prevStates[b.action].pressed;

		//アクションの現在の状態を代入
		ActionState s = currentStates[b.action];

		//すでにtrueが入っているならfalseで上書きしないようにするため論理和で代入
		s.pressed |= now;
		s.triggered |= now && !prev;
		s.released |= !now && prev;

		currentStates[b.action] = s;
	}

	//キー値の処理
	for (auto& b : keyAxisBindings)
	{
		//キーの値取得
		float v = _input.GetKeyAxis(b.pos, b.neg);

		//アクションに変数を代入
		ActionState s;
		s.value = v;
		s.pressed = (v != 0.0f);

		currentStates[b.action] = s;
	}
}

void InputMap::AddKey(const Action _action, const int _key)
{
	keyBindings.emplace_back(_action, _key);
}

void InputMap::AddKeyAxis(const Action _action, const int _pos, const int _neg)
{
	keyAxisBindings.emplace_back(_action, _pos, _neg);
}

void InputMap::AddMouseButton(const Action _action, const int _button)
{
	mouseBindings.emplace_back(_action, _button);
}

ActionState& InputMap::Get(const Action _action)
{
	ActionState empty;
	auto it = currentStates.find(_action);

	//アクションに対応した状態が存在しないなら空の状態を返す
	return it != currentStates.end() ? it->second : empty;
}
