#pragma once
#include "Component.h"
#include "DxLib.h"
#include "../CoreType/Transform.h"
#include "../CoreType/ColliderTag.h"

class GameObject;
class CollisionManager;

class OBBComponent : public Component
{
public:
	OBBComponent(CollisionManager& _collManager, GameObject& _owner, const VECTOR _center, const VECTOR _size,
		const ColliderTag _tag = ColliderTag::None, const bool _isTrigger = false, const bool _isStatic = false);
	~OBBComponent();

	void Update(const float _gameSpeed) override;

	void Draw() override;

	//センター座標を取得する関数
	VECTOR GetCenter() const { return center; }
	//サイズを取得する関数
	VECTOR GetSize() const { return size; }
	//指定した方向ベクトルを取得する関数
	VECTOR GetNormDirect(int _num) const { return normDirect[_num]; }


	//ヒット可能変数を指定する関数
	void SetCanHit(const bool _canHit) { canHit = _canHit; }
	//ヒット可能変数を取得する関数
	bool GetCanHit() const { return canHit; }

	//トリガーを指定する関数
	void SetTrigger(const bool _isTrigger) { isTrigger = _isTrigger; }
	//トリガーを取得する関数
	bool GetTrigger() const { return isTrigger; }

	//判定の押出判定変数を指定する関数
	void SetStatic(const bool _isStatic) { isStatic = _isStatic; }
	//判定の押出判定変数を取得する関数
	bool GetStatic() const { return isStatic; }

	//タグを変更する関数
	void SetTag(const ColliderTag _tag) { tag = _tag; }
	//タグを取得する関数
	ColliderTag GetTag() const { return tag; }

	//タグマスクにタグを追加する関数
	void AddTagMask(const std::initializer_list<ColliderTag> _tags) { tagMask.Add(_tags); }
	//タグマスクに渡したタグが含まれているかを調べる関数
	bool ContainsTagMask(const ColliderTag _tag) { return tagMask.Contains(_tag); }

	//オーナーの参照を取得する関数
	GameObject& GetOwner()
	{
		return owner;
	}

	//ヒットした瞬間に呼び出される関数
	void OnCollisionEnter(OBBComponent& _other);
	//ヒット中に呼び出される関数
	void OnCollisionStay(OBBComponent& _other);
	//ヒットが離れた瞬間に呼び出される関数
	void OnCollisionExit(OBBComponent& _other);

	//トリガーヒットした瞬間に呼び出される関数
	void OnTriggerEnter(OBBComponent& _other);
	//トリガーヒット中呼び出される関数
	void OnTriggerStay(OBBComponent& _other);
	//トリガーヒットが離れた瞬間に呼び出される関数
	void OnTriggerExit(OBBComponent& _other);

private:
	//中心の座標
	VECTOR center = VGet(0.0f, 0.0f, 0.0f);
	//正規化した方向ベクトル
	VECTOR normDirect[3] = { VGet(0.0f, 0.0f, 0.0f),
							VGet(0.0f, 0.0f, 0.0f),
							VGet(0.0f, 0.0f, 0.0f) };
	//大きさ
	VECTOR size = VGet(0.0f, 0.0f, 0.0f);

	//初期の中心の座標
	VECTOR firstCenter = VGet(0.0f, 0.0f, 0.0f);

	//ヒット可能かを判定する
	bool canHit = false;

	//トリガー
	bool isTrigger = false;

	//判定の押出を行うか判定するフラグ
	bool isStatic = false;

	//登録完了したかを判定
	bool isRegister = false;

	//X軸ベクトル
	const VECTOR vecX = VGet(1.0f, 0.0f, 0.0f);
	//Y軸ベクトル
	const VECTOR vecY = VGet(0.0f, 1.0f, 0.0f);
	//Z軸ベクトル
	const VECTOR vecZ = VGet(0.0f, 0.0f, 1.0f);

	//タグ
	ColliderTag tag = ColliderTag::None;

	//タグマスク
	ColliderTagMask tagMask;

	//オーナーの参照
	GameObject& owner;

	//コリジョンマネージャーの参照
	CollisionManager& collisionManager;
};

//接触時の情報
struct CollisionInfo
{
	OBBComponent* a;
	OBBComponent* b;

	//押し出す軸
	VECTOR axis;
	//押し出す値
	float penetration;
};

//接触判定を行う関数
bool IntersectOBB(OBBComponent& _a, OBBComponent& _b, CollisionInfo& _info);

float GetLenSegSize(const VECTOR _sep, const VECTOR _e1, const VECTOR _e2, const VECTOR _e3);
float GetLenSegSize(const VECTOR _sep, const VECTOR _e1, const VECTOR _e2);

void SetMinOverlap(float& _minOverlap, float _overlap, VECTOR& _axis, VECTOR _separatingAxis);