#include "InputManager.h"
#include "Dxlib.h"

void InputManager::Update()
{
	//インプットデータの生成
	InputData data{};

	//キーの状態を取得する
	GetHitKeyStateAll(data.keys);

	//マウスの状態を取得する
	data.mouse = GetMouseInput();
	GetMousePoint(&data.mousePosX, &data.mousePosY);

	//状態を更新
	state.Update(data);

	//マウスが非表示なら
	if (GetMouseDispFlag() == false)
	{
		//マウス位置を中心に固定する
		int centerX = 960, centerY = 540;
		SetMousePoint(centerX, centerY);
		state.SetPrevMousePosX(centerX);
		state.SetPrevMousePosY(centerY);
	}
}