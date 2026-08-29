#pragma once

class Stage
{
public:
	Stage(){}
	virtual ~Stage() = default;

	//更新処理
	virtual void Update(const float _gameSpeed) = 0;

	//ステージをクリアしたかを取得する関数
	bool GetStageClear() const { return isStageClear; }
	//ステージを失敗したかを取得する関数
	bool GetStageFailed() const { return isStageFailed; }

protected:
	//ステージをクリアしたかを判定する変数
	bool isStageClear = false;
	//ステージを失敗したかを判定する変数
	bool isStageFailed = false;
};