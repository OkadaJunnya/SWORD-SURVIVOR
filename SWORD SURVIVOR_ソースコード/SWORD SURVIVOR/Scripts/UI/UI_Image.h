#pragma once
#include "UIElement.h"
#include "IImageRenderer.h"
#include "Color.h"
#include <memory>

class UI_Image : public UIElement
{
public:
	UI_Image(const int _image, const Rect _rect, const int _z = 0);

	void Draw() override;

	//画像ハンドルを指定する関数
	void SetImage(const int _image) { imageHandle = _image; }
	//カラーを指定する関数
	void SetColor(const Color _color) { color = _color; }

	//画像描画処理を行うクラスを指定
	void SetImageRenderer(std::shared_ptr<IImageRenderer> _imageRenderer) { imageRenderer = _imageRenderer; }

private:
	//画像ハンドル
	int imageHandle = -1;
	//色
	Color color;

	//画像描画を行う
	std::shared_ptr<IImageRenderer> imageRenderer = nullptr;
};