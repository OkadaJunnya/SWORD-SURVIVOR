#include "UI_Button.h"
#include "DxLib.h"

UI_Button::UI_Button(const Rect _rect, const int _z)
	:UIElement(_rect, _z)
{

}

void UI_Button::Draw()
{
	//画像描画クラスが指定されているなら
	if (imageRenderer != nullptr)
	{
		//描画を行う
		imageRenderer->Draw(*this);
	}
	else
	{
		int color;

		//ボタンの状態に合わせて色を変える
		if (currentState == State::Hover)
		{
			color = GetColor(255, 0, 0);
		}
		else if (currentState == State::Pressed)
		{
			color = GetColor(255, 255, 0);
		}
		else
		{
			color = GetColor(255, 255, 255);
		}

		//Boxを描画
		DrawBox(rect.x, rect.y, rect.x + rect.w, rect.y + rect.h, color, TRUE);
	}

	//テキスト描画クラスが指定されているなら
	if (textRenderer != nullptr)
	{
		//描画を行う
		textRenderer->Draw(text, rect);
	}
}

UIElement* UI_Button::HitTest(const int _posX, const int _posY)
{
	//ヒットしたなら
	if (rect.Contains(_posX, _posY))
	{
		//自身のポインタを返す
		return this;
	}
	return nullptr;
}

bool UI_Button::OnEvent(const UIEvent& _event)
{
	if (_event.type == UIEventType::HoverEnter)
	{
		//選択フラグをtrueに
		isHover = true;
		//状態をHoverに変更
		currentState = State::Hover;
		return true;
	}
	else if (_event.type == UIEventType::HoverExit)
	{
		//選択フラグをfalseに
		isHover = false;
		//押されたフラグをfalseに
		isPressed = false;
		//状態をNormalに変更
		currentState = State::Normal;
		return true;
	}
	else if (_event.type == UIEventType::ButtonDown)
	{
		//押されたフラグをtrueに
		isPressed = true;
		//状態をPressedに変更
		currentState = State::Pressed;
		return true;
	}
	//isPressedフラグがtrueの時にクリックをしたなら処理を行う
	else if (_event.type == UIEventType::Click && isPressed)
	{
		//押されたフラグをfalseに
		isPressed = false;
		//状態をNormalに変更
		currentState = State::Normal;

		//クリック時処理が存在するなら
		if (onClick)
		{
			//クリック時処理を行う
			onClick();
		}
		return true;
	}

	return false;
}
