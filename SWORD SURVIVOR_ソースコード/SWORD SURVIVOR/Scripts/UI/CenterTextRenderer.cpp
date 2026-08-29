#include "CenterTextRenderer.h"
#include "DxLib.h"

CenterTextRenderer::CenterTextRenderer(const int _handle, const int _color)
{
	fontHandle = _handle;
	color = _color;
}

void CenterTextRenderer::Draw(const std::string& _text, const Rect _rect)
{
	//DrwaStringToHandleで描画される文字列の幅を取得する
	int w = GetDrawStringWidthToHandle(_text.c_str(), (int)_text.size(), fontHandle);
	//フォントのサイズを取得する
	int h = GetFontSizeToHandle(fontHandle);

	//取得した幅を半分で割り、中央の位置に来るよう調整する
	int x = _rect.x + (_rect.w - w) / 2;
	int y = _rect.y + (_rect.h - h) / 2;

	//調整した位置に描画
	DrawStringToHandle(x, y, _text.c_str(), color, fontHandle);
}
