#pragma once
#include "ITextRenderer.h"

class TextRenderer : public ITextRenderer
{
public:
	TextRenderer(const int _handle, const int _color);

	void Draw(const std::string& _text, const Rect _rect) override;

private:
	//フォントハンドル
	int fontHandle = -1;
	//テキストカラー
	int color = -1;
};