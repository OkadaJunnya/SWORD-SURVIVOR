#include "ImageButtonRenderer.h"
#include "UI_Button.h"
#include "DxLib.h"

ImageButtonRenderer::ImageButtonRenderer(const int _image, const Color _normal, const Color _hover,
	const Color _pressed)
{
	imageHandle = _image;
	normal = _normal;
	hover = _hover;
	pressed = _pressed;
}

void ImageButtonRenderer::Draw(UI_Button& _button)
{
	auto rect = _button.GetRect();

	//ボタンの状態に合わせて色を変える
	if (_button.GetState() == UI_Button::State::Normal)
	{
		SetDrawBright(normal.r, normal.g, normal.b);
	}
	else if (_button.GetState() == UI_Button::State::Hover)
	{
		SetDrawBright(hover.r, hover.g, hover.b);
	}
	else if (_button.GetState() == UI_Button::State::Pressed)
	{
		SetDrawBright(pressed.r, pressed.g, pressed.b);
	}

	//Rectの値に合わせて描画
	DrawExtendGraph(rect.x, rect.y, rect.x + rect.w, rect.y + rect.h, imageHandle, TRUE);

	//スクリーンの色を戻す
	SetDrawBright(255, 255, 255);
}
