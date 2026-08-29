#include "GameObject.h"

GameObject::~GameObject()
{
	//モデルハンドルが存在するなら
	if (modelHandle != -1)
	{
		//モデルハンドル削除
		MV1DeleteModel(modelHandle);
	}

	//生存フラグをfalseに変更
	isAlive = false;
}

void GameObject::Update(const float _gameSpeed)
{
	UpdateObject(_gameSpeed);
	UpdateComponent(_gameSpeed);
}

void GameObject::UpdateComponent(const float _gameSpeed)
{
	for (auto& component : components)
	{
		//コンポーネントの更新
		component->Update(_gameSpeed);
	}
}

void GameObject::Draw()
{
	for (auto& component : components)
	{
		//コンポーネントの描画
		component->Draw();
	}
}