#pragma once
#include "DxLib.h"
#include "../Component/OBBComponent.h"
#include <vector>
#include <set>

class CollisionManager
{
public:
	CollisionManager(){}

	//OBBを登録する
	void Register(OBBComponent* _obb);
	//OBBの登録を解除する関数
	void Unregister(OBBComponent* _obb);

	//更新処理
	void Update();

	//OBB群を取得
	std::vector<OBBComponent*> GetOBBs() const { return obbs; }
	//接触時の情報をすべて取得する関数
	std::vector<CollisionInfo>& GetContacts() { return contacts; }

private:
	//OBBのペア
	using Pair = std::pair<OBBComponent*, OBBComponent*>;

	//ひとつ前の処理時のPair
	std::set<Pair> prevPairs;
	//現在の処理時のPair
	std::set<Pair> currentPairs;

	//OBB群
	std::vector<OBBComponent*> obbs;
	//OBBの追加キュー
	std::vector<OBBComponent*> obbAddQueue;
	//OBBの削除キュー
	std::vector<OBBComponent*> obbRemoveQueue;
	//接触時の情報を保存する変数群
	std::vector<CollisionInfo> contacts;

	//Pairの作成
	static Pair MakePair(OBBComponent* _a, OBBComponent* _b);

	//OBB同士がヒットした時の処理をする関数
	void OnOBBEnter(const Pair& _p);
	//OBB同士がヒット中の処理をする関数
	void OnOBBStay(const Pair& _p);
	//OBB同士のヒットが離れたときの処理をする関数
	void OnOBBExit(const Pair& _p);

	//追加キューのOBBを追加する関数
	void AddOBB();
	//削除キューのOBBを削除する関数
	void RemoveOBB();
};