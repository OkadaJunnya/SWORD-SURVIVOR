#include "UI_Image.h"
#include "DxLib.h"

UI_Image::UI_Image(const int _image, const Rect _rect, const int _z)
	:UIElement(_rect, _z)
{
	imageHandle = _image;
}

void UI_Image::Draw()
{
	//スクリーンの色を変える
	SetDrawBright(color.r, color.g, color.b);

	//画像描画クラスが指定されているなら
	if (imageRenderer != nullptr)
	{
		//描画を行う
		imageRenderer->Draw(imageHandle, rect);
	}
	else
	{
		//画像を描画
		DrawExtendGraph(rect.x, rect.y, rect.x + rect.w, rect.y + rect.h, imageHandle, TRUE);
	}

	//スクリーンの色を戻す
	SetDrawBright(255, 255, 255);
}