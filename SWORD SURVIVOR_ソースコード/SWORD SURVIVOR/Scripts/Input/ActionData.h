#pragma once

enum class Action
{
	MoveX,
	MoveZ,
	Run,
	Attack,
	Dodge,
};

struct ActionState
{
	//‰Ÿ‚³‚ê‚Ä‚¢‚é‚©‚ğ”»’è‚·‚é•Ï”
	bool pressed = false;
	//‰Ÿ‚³‚ê‚½uŠÔ‚©‚ğ”»’è‚·‚é•Ï”
	bool triggered = false;
	//—£‚³‚ê‚½uŠÔ‚©‚ğ”»’è‚·‚é•Ï”
	bool released = false;
	//’l
	float value = 0.0f;
};