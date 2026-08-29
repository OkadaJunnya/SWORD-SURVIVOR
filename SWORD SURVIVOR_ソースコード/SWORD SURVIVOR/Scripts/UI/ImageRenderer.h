#pragma once
#include "IImageRenderer.h"

class ImageRenderer : public IImageRenderer
{
public:
	ImageRenderer(){}

	void Draw(const int _image, const  Rect _rect) override;
};