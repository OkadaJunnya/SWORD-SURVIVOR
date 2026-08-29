#include "PlayerAttack_Sword.h"
#include "../Manager/CollisionManager.h"
#include "../Component/AttackComponent.h"

PlayerAttack_Sword::PlayerAttack_Sword(Player& _owner, GameContext& _context, const VECTOR _center,
	const VECTOR _size)
	:PlayerAttack(_owner, _context, _center, _size)
{
	//モデルの剣のフレームを取得
	attackFrame = MV1SearchFrame(owner.GetModelHandle(), "mixamorig:RightHandPinky2");
}

void PlayerAttack_Sword::UpdateObject(const float _gameSpeed)
{
	//フレームから座標を取得し自身の座標を変更する
	SetPosition(MV1GetFramePosition(owner.GetModelHandle(), attackFrame));
	//フレームから行列を取得し自身の回転を変更する
	SetRotation(MatrixToQuaternion(MV1GetFrameLocalWorldMatrix(owner.GetModelHandle(), attackFrame)));
}