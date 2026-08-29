#pragma once
#include "UIElement.h"
#include "ITextRenderer.h"
#include <memory>
#include <functional>

class UI_Text : public UIElement
{
public:
	UI_Text(const std::string& _text, const Rect _rect, const int _z = 0);

	void Update() override;

	void Draw() override;

	//テキストを指定する関数
	void SetText(const std::string& _text) { text = _text; }
	//テキスト関数を指定する関数
	void SetTextFunc(const std::function<std::string()>& _textFunc) { textFunc = _textFunc; }

	//テキスト描画を行うクラスを指定する関数
	void SetTextRenderer(std::shared_ptr<ITextRenderer> _textRenderer)
	{
		textRenderer = _textRenderer;
	}

private:
	//テキスト
	std::string text = "";
	//テキスト関数
	std::function<std::string()> textFunc;

	//テキスト描画を行う
	std::shared_ptr<ITextRenderer> textRenderer = nullptr;
};