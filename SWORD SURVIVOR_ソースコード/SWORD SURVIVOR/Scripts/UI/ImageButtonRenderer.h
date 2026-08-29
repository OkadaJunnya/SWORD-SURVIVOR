#pragma once
#include "Color.h"
class UI_Button;

class ImageButtonRenderer
{
public:
	ImageButtonRenderer(const int _image, const Color _normal, const Color _hover, const Color _pressed);

	//描画処理
	void Draw(UI_Button& _button);

private:
	//画像ハンドル
	int imageHandle = -1;
	//通常時の色
	Color normal;
	//選択時の色
	Color hover;
	//押したときの色
	Color pressed;
};