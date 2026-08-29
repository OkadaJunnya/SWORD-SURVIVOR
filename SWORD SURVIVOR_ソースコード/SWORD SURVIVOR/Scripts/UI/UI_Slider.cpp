#include "UI_Slider.h"
#include "DxLib.h"

UI_Slider::UI_Slider(const int _imageHandle, const Rect _rect, const int _z)
	:UIElement(_rect, _z)
{
	imageHandle = _imageHandle;
}

void UI_Slider::Update()
{
	//スライダー関数があるなら
	if (sliderFunc)
	{
		//スケールを関数から受け取る
		scale = sliderFunc();

		//スケールを0～1に制限
		if (scale > 1.0f)
		{
			scale = 1.0f;
		}
		else if (scale < 0.0f)
		{
			scale = 0.0f;
		}
	}
}

void UI_Slider::Draw()
{
	//スクリーンの色を変える
	SetDrawBright(color.r, color.g, color.b);

	//画像描画クラスが指定されているなら
	if (imageRenderer != nullptr)
	{
		//描画を行う
		imageRenderer->Draw(imageHandle, Rect{ rect.x,rect.y,(int)(rect.w * scale), rect.h });
	}
	else
	{
		//画像を描画
		DrawExtendGraph(rect.x, rect.y, rect.x + (int)(rect.w * scale), rect.y + rect.h, imageHandle, TRUE);
	}

	//スクリーンの色を戻す
	SetDrawBright(255, 255, 255);
}
