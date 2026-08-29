#pragma once
#include "../UI/UIElement.h"
#include "../System/UIEventSystem.h"
#include <vector>
#include <memory>

class UIManager
{
public:
	UIManager(){}

	//更新処理
	void Update(UIEventSystem& _eventSystem);

	//描画処理
	void Draw();

	//UIの追加を予約する関数
	void RequestAddUI(std::unique_ptr<UIElement> _uiElement);
	//全てのUIをクリアする関数
	void ClearAllUIs();

private:
	//UI群
	std::vector<std::unique_ptr<UIElement>> uiElements;
	//UIのキュー
	std::vector<std::unique_ptr<UIElement>> uiElementsQueue;

	//現在の選択対象のUIポインタ
	UIElement* currentHover = nullptr;

	//UIの選択処理を行う関数
	void UpdateHover(const int _posX, const int _posY);
	//UIのイベント処理を行う関数
	void Dispatch(UIEvent& _event);

	//処理用にソートを行う関数
	void SortByZ();
	//描画用にソートを行う関数
	void DrawSortByZ();

	//渡した座標がUIとヒットしたかを判定する関数
	UIElement* HitTestUI(std::unique_ptr<UIElement>& _ui, const int _posX, const int _posY);

	//UIの追加を行う関数
	void ApplyAddUI();
	//UIの削除を行う関数
	void DestroyUI();
};