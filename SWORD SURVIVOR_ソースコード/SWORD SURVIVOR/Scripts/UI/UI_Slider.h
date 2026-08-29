#pragma once
#include "UIElement.h"
#include "IImageRenderer.h"
#include "Color.h"
#include <memory>
#include <functional>

class UI_Slider : public UIElement
{
public:
	UI_Slider(int _imageHandle, Rect _rect, int _z = 0);

	void Update() override;

	void Draw() override;

	//画像ハンドルを指定する関数
	void SetImage(const int _image) { imageHandle = _image; }
	//カラーを指定する関数
	void SetColor(const Color _color) { color = _color; }
	//スケールを取得する関数
	float GetScale() const { return scale; }
	//スライダー関数を指定する関数
	void SetSliderFunc(const std::function<float()>& _sliderFunc) { sliderFunc = _sliderFunc; }

	//画像描画を行うクラスを指定する関数
	void SetImageRenderer(std::shared_ptr<IImageRenderer> _imageRenderer) { imageRenderer = _imageRenderer; }

private:
	//画像ハンドル
	int imageHandle = -1;
	//色
	Color color;
	//スケール
	float scale = 1.0f;
	//スライダー関数
	std::function<float()> sliderFunc;

	//画像描画を行う
	std::shared_ptr<IImageRenderer> imageRenderer = nullptr;
};