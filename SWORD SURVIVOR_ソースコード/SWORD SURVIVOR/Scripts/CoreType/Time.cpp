#include "Time.h"
#include "../GameMain/Game.h"

float Time::deltaTime = 0.0f;
float Time::totalTime = 0.0f;

void Time::Update(const float _gameSpeed)
{
	Time::deltaTime = _gameSpeed / FPS;
	Time::totalTime += Time::deltaTime;
}