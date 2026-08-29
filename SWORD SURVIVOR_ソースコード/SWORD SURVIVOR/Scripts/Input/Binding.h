#pragma once
#include "ActionData.h"

struct KeyBinding
{
	KeyBinding(const Action _action, const int _key) :action(_action), key(_key) {}

	//アクション
	Action action;
	//キー
	int key;
};

struct KeyAxisBinding
{
	KeyAxisBinding(const Action _action, const int _pos, const int _neg) :action(_action), pos(_pos), neg(_neg) {}

	//アクション
	Action action;
	//正方向のキー
	int pos;
	//負方向のキー
	int neg;
};

struct MouseBinding
{
	MouseBinding(const Action _action, const int _button) :action(_action), button(_button) {}

	//アクション
	Action action;
	//ボタン
	int button;
};