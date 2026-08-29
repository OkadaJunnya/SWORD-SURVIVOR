#pragma once
#include "UIElement.h"
#include <vector>
#include <memory>

class UI_Canvas : public UIElement
{
public:
	UI_Canvas(const Rect _rect, const int _z = 0);

	void Update() override;

	void Draw() override;

	UIElement* HitTest(const int _posX, const int _posY) override;

	//子UIの追加を予約する関数
	void RequestAddChild(std::unique_ptr<UIElement> _child);

private:
	//子UI
	std::vector<std::unique_ptr<UIElement>> children;
	//子UIキュー
	std::vector<std::unique_ptr<UIElement>> childrenQueue;

	//処理用にソートを行う関数
	void SortByZ();
	//描画用にソートを行う関数
	void DrawSortByZ();

	//UIの追加を行う関数
	void ApplyAddChild();
	//UIの削除を行う関数
	void DestroyChild();
};