#pragma once
#include <array>

struct InputData
{
	//キーボードの状態
	char keys[256];

	//マウスボタンの状態
	int mouse;

	//マウス座標X
	int mousePosX;

	//マウス座標Y
	int mousePosY;
};

struct InputState
{
	//更新処理
	void Update(const InputData& _data);

	//指定したキーが押されているかを取得する関数
	bool IsKeyPressed(const int _key) const { return currentKey[_key]; }
	//指定したキーが押された瞬間かを取得する関数
	bool IsKeyTriggerd(const int _key) const { return currentKey[_key] && !prevKey[_key]; }
	//指定したキーが離された瞬間かを取得する関数
	bool IsKeyReleased(const int _key) const { return !currentKey[_key] && prevKey[_key]; }

	//二つのキー(正方向、負方向)が押されているかを調べ、値を返す関数
	float GetKeyAxis(const int _pos, const int _neg)
	{
		return (currentKey[_pos] ? 1.0f : 0.0f) - (currentKey[_neg] ? 1.0f : 0.0f);
	}

	//指定したマウスボタンが押されているかを取得する関数
	bool IsMousePressed(const int _button) const { return (currentMouse & _button) != 0; }
	//指定したマウスボタンが押された瞬間かを取得する関数
	bool IsMouseTriggerd(const int _button) const { return (currentMouse & _button) && !(prevMouse & _button); }
	//指定したマウスボタンが離された瞬間かを取得する関数
	bool IsMouseReleased(const int _button) const { return !(currentMouse & _button) && (prevMouse & _button); }

	//マウスの座標Xを取得する関数
	int GetMousePosX() const { return currentMousePosX; }
	//マウスの座標Yを取得する関数
	int GetMousePosY() const { return currentMousePosY; }

	//ひとつ前の処理時のマウス座標Xをセットする関数
	void SetPrevMousePosX(const int _prevPosX) { prevMousePosX = _prevPosX; }
	//ひとつ前の処理時のマウス座標Yをセットする関数
	void SetPrevMousePosY(const int _prevPosY) { prevMousePosY = _prevPosY; }

	//マウスの移動座標Xを取得する関数
	int GetMousePosDeltaX() const { return currentMousePosX - prevMousePosX; }
	//マウスの移動座標Yを取得する関数
	int GetMousePosDeltaY() const { return currentMousePosY - prevMousePosY; }

private:
	//現在キーボードの状態
	std::array<bool, 256> currentKey{};
	//ひとつ前のキーボードの状態
	std::array<bool, 256> prevKey{};

	//マウスボタンの状態
	int currentMouse = -1;
	//ひとつ前のボタンの状態
	int prevMouse = -1;

	//現在のマウス座標X
	int currentMousePosX = 0;
	//現在のマウス座標Y
	int currentMousePosY = 0;
	//ひとつ前のマウス座標X
	int prevMousePosX = 0;
	//ひとつ前のマウス座標Y
	int prevMousePosY = 0;
};