#pragma once
#include <memory>

class Component
{
public:
	Component(){}
	virtual ~Component() = default;

	//更新処理
	virtual void Update(const float _gameSpeed){}

	//描画処理
	virtual void Draw(){}

	//優先度を取得
	int GetPriority() const { return priority; }

protected:
	//優先度(数字が小さいものを先に処理する)
	int priority = 0;
};