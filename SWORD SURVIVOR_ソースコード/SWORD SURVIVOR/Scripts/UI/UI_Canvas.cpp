#include "UI_Canvas.h"
#include <algorithm>

UI_Canvas::UI_Canvas(const Rect _rect, const int _z)
	:UIElement(_rect, _z)
{
}

void UI_Canvas::Update()
{
	DestroyChild();
	ApplyAddChild();

	SortByZ();

	for (auto& child : children)
	{
		//表示フラグがtrueでないなら
		if (!child->GetVisible())
		{
			//次の子のUIに移る
			continue;
		}
		//子のUIを更新
		child->Update();
	}

	DestroyChild();
	ApplyAddChild();
}

void UI_Canvas::Draw()
{
	DrawSortByZ();
	for (auto& child : children)
	{
		//表示フラグがtrueでないなら
		if (!child->GetVisible())
		{
			//次の子のUIに移る
			continue;
		}
		//子のUIを描画
		child->Draw();
	}
}

UIElement* UI_Canvas::HitTest(const int _posX, const int _posY)
{
	for (auto& child : children)
	{
		//表示フラグがtrueでないなら
		if (!child->GetVisible())
		{
			//次の子のUIに移る
			continue;
		}

		//子にヒットしたなら
		if (child->GetRect().Contains(_posX, _posY))
		{
			//子のポインタを返す
			return child.get();
		}
	}
	return nullptr;
}

void UI_Canvas::RequestAddChild(std::unique_ptr<UIElement> _child)
{
	//UIのキューに追加
	childrenQueue.emplace_back(std::move(_child));
}

void UI_Canvas::SortByZ()
{
	//判定を行う順(Zが高い順)に並び替える
	std::sort(children.begin(), children.end(), [](const auto& a, const auto& b)
		{
			return a->GetZ() > b->GetZ();
		});
}

void UI_Canvas::DrawSortByZ()
{
	//描画を行う順(Zが低い順)に並び替える
	std::sort(children.begin(), children.end(), [](const auto& a, const auto& b)
		{
			return a->GetZ() < b->GetZ();
		});
}

void UI_Canvas::ApplyAddChild()
{
	for (auto& child : childrenQueue)
	{
		//キューのUIをUI群に追加
		children.emplace_back(std::move(child));
	}

	//キューをクリア
	childrenQueue.clear();
}

void UI_Canvas::DestroyChild()
{
	//デストロイフラグがtrueのオブジェクトを末尾に移動
	auto destroychildren = std::remove_if(children.begin(), children.end(),
		[](std::unique_ptr<UIElement>& uiElement) { return uiElement->GetDestroy(); });

	//末尾のオブジェクトを削除
	children.erase(destroychildren, children.end());
}
