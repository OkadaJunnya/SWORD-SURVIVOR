#include "UIManager.h"
#include <algorithm>

void UIManager::Update(UIEventSystem& _eventSystem)
{
	DestroyUI();
	ApplyAddUI();

	SortByZ();

	for (auto& event : _eventSystem.GetEvent())
	{
		if (event.type == UIEventType::HoverMove)
		{
			//選択処理を行う
			UpdateHover(event.posX, event.posY);
		}
		else
		{
			//HoverMove以外のイベントの処理
			Dispatch(event);
		}
	}

	for (auto& ui : uiElements)
	{
		//表示フラグがtrueでないなら
		if (!ui->GetVisible())
		{
			//次のUIに移る
			continue;
		}
		//UIの更新
		ui->Update();
	}

	DestroyUI();
	ApplyAddUI();
}

void UIManager::Draw()
{
	DrawSortByZ();
	for (auto& ui : uiElements)
	{
		//表示フラグがtrueでないなら
		if (!ui->GetVisible())
		{
			//次のUIに移る
			continue;
		}
		//UIの描画
		ui->Draw();
	}
}

void UIManager::RequestAddUI(std::unique_ptr<UIElement> _uiElement)
{
	//UIのキューに追加
	uiElementsQueue.emplace_back(std::move(_uiElement));
}

void UIManager::ClearAllUIs()
{
	uiElements.clear();
	uiElementsQueue.clear();
}

void UIManager::UpdateHover(const int _posX, const int _posY)
{
	//選択対象のUIを受け取るポインタ事前に作成
	UIElement* newHover = nullptr;

	for (auto& ui : uiElements)
	{
		UIElement* hitUI = HitTestUI(ui, _posX, _posY);
		if (hitUI)
		{
			//選択対象があるならポインタを取得
			newHover = hitUI;
			//当たり判定を行うのは1つだけでよいのでbreak
			break;
		}
	}

	//選択対象が現在の選択対象と一致しないなら
	if (newHover != currentHover)
	{
		if (currentHover != nullptr && currentHover->GetAlive() == true)
		{
			//現在の選択対象のExitイベントを行う
			currentHover->OnEvent({ UIEventType::HoverExit, _posX, _posY });
		}
		if (newHover != nullptr && newHover->GetAlive() == true)
		{
			//選択対象のEnterイベントを行う
			newHover->OnEvent({ UIEventType::HoverEnter, _posX, _posY });
		}

		//現在の選択対象を変更
		currentHover = newHover;
	}

	if (currentHover)
	{
		currentHover->OnEvent({ UIEventType::HoverMove, _posX, _posY });
	}
}

void UIManager::Dispatch(UIEvent& _event)
{
	for (auto& ui : uiElements)
	{
		UIElement* hitUI = HitTestUI(ui, _event.posX, _event.posY);
		if (hitUI && hitUI->OnEvent(_event))
		{
			//ヒット判定は一つめに当たったUIだけでよい
			break;
		}
	}
}

void UIManager::SortByZ()
{
	//判定を行う順(Zが高い順)に並び替える
	std::sort(uiElements.begin(), uiElements.end(), [](const auto& a, const auto& b)
		{
			return a->GetZ() > b->GetZ();
		});
}

void UIManager::DrawSortByZ()
{
	//描画を行う順(Zが低い順)に並び替える
	std::sort(uiElements.begin(), uiElements.end(), [](const auto& a, const auto& b)
		{
			return a->GetZ() < b->GetZ();
		});
}

UIElement* UIManager::HitTestUI(std::unique_ptr<UIElement>& _ui, const int _posX, const int _posY)
{
	//表示フラグがtrueなら
	if (_ui->GetVisible())
	{
		UIElement* hitUI;
		//座標を渡し、判定を行う
		hitUI = _ui->HitTest(_posX, _posY);
		return hitUI;
	}
	return nullptr;
}

void UIManager::ApplyAddUI()
{
	for (auto& uiElement : uiElementsQueue)
	{
		//キューのUIをUI群に追加
		uiElements.emplace_back(std::move(uiElement));
	}

	//キューをクリア
	uiElementsQueue.clear();
}

void UIManager::DestroyUI()
{
	//デストロイフラグがtrueのオブジェクトを末尾に移動
	auto destroyUIs = std::remove_if(uiElements.begin(), uiElements.end(),
		[](std::unique_ptr<UIElement>& uiElement) { return uiElement->GetDestroy(); });

	//末尾のオブジェクトを削除
	uiElements.erase(destroyUIs, uiElements.end());
}
