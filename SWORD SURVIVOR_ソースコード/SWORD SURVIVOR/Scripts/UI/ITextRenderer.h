#pragma once
#include "UIElement.h"
#include <string>

class ITextRenderer
{
public:
	//•`‰æˆ—
	virtual void Draw(const std::string& _text, const Rect _rect) = 0;
};