#pragma once
#include "ChoiceData.h"
#include "../UI/UIElement.h"
#include "../UI/UI_Canvas.h"
#include "../UI/ImageButtonRenderer.h"
#include "../UI/ITextRenderer.h"
#include "../Player/Player.h"
#include "../Manager/GameStateManager.h"
#include "../GameMain/GameContext.h"
#include <memory>
#include <vector>

class ChoiceBuffUIFactory
{
public:
	ChoiceBuffUIFactory(){}

	//バフ選択UIを作成する関数
	std::unique_ptr<UIElement> Create(std::vector<ChoiceData> _datas, Player& _player,
		GameContext* _context);

	//ボタンの画像描画を行うクラスを指定する関数
	void SetButtonImageRenderer(std::shared_ptr<ImageButtonRenderer> _imageRenderer)
	{
		imageRenderer = _imageRenderer;
	}
	//名前のテキスト描画を行うクラスを指定する関数
	void SetNameTextRenderer(std::shared_ptr<ITextRenderer> _textRenderer)
	{
		nameTextRenderer = _textRenderer;
	}
	//説明文のテキスト描画を行うクラスを指定する関数
	void SetDescribeTextRenderer(std::shared_ptr<ITextRenderer> _textRenderer)
	{
		describeTextRenderer = _textRenderer;
	}

private:
	//ボタンの高さ
	int uiHeight = 400;
	//ボタンの幅
	int uiWidth = 300;
	//ボタンのx座標の中心
	int centerX = 960;
	//ボタンのy座標
	int y = 450 - uiHeight / 2;
	//ボタンの間隔
	int spacing = 100;

	//選択のデータ
	std::vector<ChoiceData> datas;

	//バフ選択キャンバスのポインタ
	UI_Canvas* choiceBuffCanvasRef = nullptr;

	//コンテキストのポインタ
	GameContext* context = nullptr;

	//ボタンの画像描画を行う
	std::shared_ptr<ImageButtonRenderer> imageRenderer = nullptr;
	//テキスト描画を行う
	std::shared_ptr<ITextRenderer> nameTextRenderer = nullptr;
	//テキスト描画を行う
	std::shared_ptr<ITextRenderer> describeTextRenderer = nullptr;
};