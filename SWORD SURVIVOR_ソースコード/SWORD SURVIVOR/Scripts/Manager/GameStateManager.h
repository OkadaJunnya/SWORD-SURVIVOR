#pragma once

class GameStateManager
{
public:
	GameStateManager(){}

	enum class State
	{
		Play,
		Pause,
		Exit,
	};

	//State‚ğ•ÏX‚·‚éŠÖ”
	void ChangeState(const State _state) { currentState = _state; }

	//State‚ğæ“¾‚·‚éŠÖ”
	State GetState() const { return currentState; }

private:
	//Œ»İ‚ÌState
	State currentState = State::Play;
};