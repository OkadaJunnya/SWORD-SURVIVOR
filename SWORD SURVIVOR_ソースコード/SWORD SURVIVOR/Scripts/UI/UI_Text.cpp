#include "UI_Text.h"
#include "DxLib.h"

UI_Text::UI_Text(const std::string& _text, const Rect _rect, const int _z)
	:UIElement(_rect, _z)
{
	text = _text;
}

void UI_Text::Update()
{
	//テキスト関数があるなら
	if (textFunc)
	{
		//テキストを関数から受け取る
		text = textFunc();
	}
}

void UI_Text::Draw()
{
	//テキスト描画クラスが指定されているなら
	if (textRenderer != nullptr)
	{
		//描画を行う
		textRenderer->Draw(text, rect);
	}
	else
	{
		//画像を描画
		DrawString(rect.x, rect.y, text.c_str(), GetColor(255, 255, 255));
	}
}
