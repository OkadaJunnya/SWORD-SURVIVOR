#pragma once
#include "UIElement.h"
#include "ImageButtonRenderer.h"
#include "ITextRenderer.h"
#include "../Manager/InputManager.h"
#include <memory>
#include <functional>
#include <string>

class UI_Button : public UIElement
{
public:
	UI_Button(const Rect _rect, const int _z = 0);

	enum class State
	{
		Normal,
		Hover,
		Pressed,
		Disabled,
	};

	void Draw() override;

	UIElement* HitTest(const int _posX, const int _posY) override;
	bool OnEvent(const UIEvent& _event) override;

	//テキストを指定する関数
	void SetText(const std::string& _text) { text = _text; }
	//クリック時の関数を指定指定する関数
	void SetOnClick(const std::function<void()>& _func){ onClick = _func; }

	//画像描画を行うクラスを指定する関数
	void SetImageRenderer(std::shared_ptr<ImageButtonRenderer> _imageRenderer) 
	{
		imageRenderer = _imageRenderer;
	}
	//テキスト描画を行うクラスを指定する関数
	void SetTextRenderer(std::shared_ptr<ITextRenderer> _textRenderer)
	{
		textRenderer = _textRenderer;
	}

	//ボタンの状態を取得する関数
	State GetState() const { return currentState; }

private:
	//現在のボタンの状態
	State currentState = State::Normal;
	//ボタンが選択されているかを判定するフラグ
	bool isHover = false;
	//ボタンが押されているかを判定するフラグ
	bool isPressed = false;
	//テキスト
	std::string text = "";
	//クリック時に処理を行う関数
	std::function<void()> onClick;

	//ボタンの画像描画を行う
	std::shared_ptr<ImageButtonRenderer> imageRenderer = nullptr;
	//テキスト描画を行う
	std::shared_ptr<ITextRenderer> textRenderer = nullptr;
};