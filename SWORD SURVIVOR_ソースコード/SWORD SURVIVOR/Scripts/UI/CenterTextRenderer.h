#pragma once
#include "ITextRenderer.h"

class CenterTextRenderer : public ITextRenderer
{
public:
	CenterTextRenderer(const int _handle, const int _color);

	void Draw(const std::string& _text, const Rect _rect) override;

private:
	//フォントハンドル
	int fontHandle = -1;
	//テキストカラー
	int color = -1;
};