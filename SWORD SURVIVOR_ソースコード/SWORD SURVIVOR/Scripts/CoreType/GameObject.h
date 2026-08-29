#pragma once
#include "DxLib.h"
#include "Quaternion.h"
#include "Transform.h"
#include "../Component/Component.h"
#include "../Component/OBBComponent.h"
#include <vector>
#include <memory>
#include <utility>
#include <algorithm>

enum class RenderLayer : uint8_t
{
	Stage,
	None,
	Character,
};

class GameObject
{
public:
	GameObject(){}
	virtual ~GameObject();

	//更新処理
	void Update(const float _gameSpeed);

	//描画処理
	void Draw();

	//座標を指定する関数
	void SetPosition(const VECTOR _pos) { transform.SetPosition(_pos); }
	//座標を渡された値分増加する関数
	void AddPosition(const VECTOR _addPos) { transform.AddPosition(_addPos); }
	//座標を取得する関数
	VECTOR GetPosition() const { return transform.GetPosition(); }
	
	//回転を指定する関数
	void SetRotation(const Quaternion _rot) { transform.SetRotation(_rot); }
	//回転を取得する関数
	Quaternion GetRotation() const { return transform.GetRotation(); }
	
	//3Dモデルハンドルを取得する関数
	int GetModelHandle() const { return modelHandle; }
	//描画レイヤーを取得する関数
	int GetRendererLayer() const { return (int)rendererLayer; }
	
	//削除フラグを指定する関数
	void SetDestroy(const bool _isDestroy) { isDestroy = _isDestroy; }
	//削除フラグを取得する関数
	bool GetDestroy() const { return isDestroy; }	
	//生存フラグを取得する関数
	bool GetAlive() const { return isAlive; }

	//ヒットした瞬間に呼び出される関数
	virtual void OnCollisionEnter(OBBComponent& _other){}
	//ヒット中に呼び出される関数
	virtual void OnCollisionStay(OBBComponent& _other){}
	//ヒットが離れた瞬間に呼び出される関数
	virtual void OnCollisionExit(OBBComponent& _other){}

	//トリガーヒットした瞬間に呼び出される関数
	virtual void OnTriggerEnter(OBBComponent& _other){}
	//トリガーヒット中呼び出される関数
	virtual void OnTriggerStay(OBBComponent& _other){}
	//トリガーヒットが離れた瞬間に呼び出される関数
	virtual void OnTriggerExit(OBBComponent& _other){}

	//コンポーネントを追加する関数
	template<class T, class... Args>
	T& AddComponent(Args&&... _args)
	{
		auto component = std::make_unique<T>(std::forward<Args>(_args)...);

		T* raw = component.get();

		components.emplace_back(std::move(component));

		//コンポーネントを優先度順に並び変える
		std::sort(components.begin(), components.end(),
			[](const auto& a, const auto& b) 
			{
				return a->GetPriority() < b->GetPriority();
			});

		return *raw;
	}
	
	//コンポーネントを取得する関数
	template<class T>
	T* GetComponent()
	{
		for (auto& component : components) 
		{
			if (auto p = dynamic_cast<T*>(component.get()))
				return p;
		}
		return nullptr;
	}

	//トランスフォームの参照を取得する関数
	Transform& GetTransform() { return transform; }

protected:
	//トランスフォーム
	Transform transform;

	//3Dモデルハンドル
	int modelHandle = -1;
	//描画レイヤー
	RenderLayer rendererLayer = RenderLayer::None;

	//自信を削除するかを判定するフラグ
	bool isDestroy = false;

	//オブジェクトの更新処理
	virtual void UpdateObject(const float _gameSpeed) = 0;

private:
	//コンポーネントリスト
	std::vector<std::unique_ptr<Component>> components;

	//生存フラグ
	bool isAlive = true;

	//コンポーネントの更新処理
	void UpdateComponent(const float _gameSpeed);
};