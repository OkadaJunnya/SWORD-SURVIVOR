#include "InputState.h"

void InputState::Update(const InputData& _data)
{
	//‚Ğ‚Æ‚Â‘O‚Ìˆ—‚Ì’l‚ğ‘ã“ü
	prevKey = currentKey;
	prevMouse = currentMouse;
	prevMousePosX = currentMousePosX;
	prevMousePosY = currentMousePosY;

	//“n‚³‚ê‚½’l‚ğ‘ã“ü
	for (int i = 0; i < 256; i++)
	{
		currentKey[i] = (_data.keys[i] != 0);
	}
	currentMouse = _data.mouse;
	currentMousePosX = _data.mousePosX;
	currentMousePosY = _data.mousePosY;
}
