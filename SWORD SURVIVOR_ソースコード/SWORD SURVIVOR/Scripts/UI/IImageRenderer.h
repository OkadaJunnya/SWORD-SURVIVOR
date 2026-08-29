#pragma once
#include "UIElement.h"
#include <string>

class IImageRenderer
{
public:
	//•`‰æˆ—
	virtual void Draw(const int _image, const Rect _rect) = 0;
};
