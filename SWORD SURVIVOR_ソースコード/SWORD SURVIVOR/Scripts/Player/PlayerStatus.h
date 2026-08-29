#pragma once
#include "../Manager/BuffManager.h"

struct PlayerStatus
{
	//ベースとなる最大体力
	int baseMaxHP = 100;

	//最大体力
	int maxHP = baseMaxHP;

	//体力
	int hp = maxHP;

	//ベースとなる最大体力
	float baseAttackPower = 4.0f;

	//攻撃力
	float attackPower = baseAttackPower;

	//ベースとなる移動速度
	float baseMoveSpeed = 2.5f;

	//移動速度
	float moveSpeed = baseMoveSpeed;

	//走る速度
	float runPower = 2.5f;

	//回転速度
	float rotateSpeed = 0.17f;

	//アニメーション速度
	float animSpeed = 1.0f;

	//ベースとなる攻撃速度
	float baseAttackSpeed = animSpeed;

	//攻撃速度
	float attackSpeed = baseAttackSpeed;

	//バフを管理する
	BuffManager buffManager;
};