#include "TextRenderer.h"
#include "DxLib.h"

TextRenderer::TextRenderer(const int _handle, const int _color)
{
	fontHandle = _handle;
	color = _color;
}

void TextRenderer::Draw(const std::string& _text, const Rect _rect)
{
	//Rect‚Ì’l‚É‡‚í‚¹‚Ä•`‰æ
	DrawStringToHandle(_rect.x, _rect.y, _text.c_str(), color, fontHandle);
}
