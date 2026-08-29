#pragma once
#include "UIEvent.h"

struct Rect
{
	Rect(const int _x, const int _y, const int _w, const int _h) :x(_x), y(_y), w(_w), h(_h) {}

	//X座標
	int x;
	//Y座標
	int y;
	//幅
	int w;
	//高さ
	int h;

	//渡された座標との交差判定を行う
	bool Contains(const int _posX, const int _posY)
	{
		return _posX >= x && _posX <= x + w &&
			_posY >= y && _posY <= y + h;
	}
};

class UIElement
{
public:
	UIElement(const Rect _rect, const int _z) : rect(_rect), z(_z) {}
	virtual ~UIElement() { isAlive = false; }

	//更新処理
	virtual void Update(){}

	//描画処理
	virtual void Draw() = 0;

	//渡された座標とのヒット判定を行う関数
	virtual UIElement* HitTest(const int _posX, const int _posY) { return nullptr; }
	//イベントが発生したのかを返す関数
	virtual bool OnEvent(const UIEvent& _event) { return false; }

	//UIの座標に関するデータを取得する関数
	Rect& GetRect() { return rect; }

	//ソート順を取得する関数
	int GetZ() const { return z; }

	//表示フラグを指定する関数
	bool GetVisible() const { return isVisible; }
	//表示フラグを取得する関数
	void SetVisible(const bool _isVisible) { isVisible = _isVisible; }

	//生存フラグを指定する関数
	void SetDestroy(const bool _isDestroy) { isDestroy = _isDestroy; }
	//生存フラグを取得する関数
	bool GetDestroy() const { return isDestroy; }

	//生存フラグを取得する関数
	bool GetAlive() const { return isAlive; }

protected:
	//UIの座標と大きさ
	Rect rect;
	//ソート順
	int z = 0;

	//表示フラグ
	bool isVisible = true;
	//削除フラグ
	bool isDestroy = false;
	//生存フラグ
	bool isAlive = true;
};