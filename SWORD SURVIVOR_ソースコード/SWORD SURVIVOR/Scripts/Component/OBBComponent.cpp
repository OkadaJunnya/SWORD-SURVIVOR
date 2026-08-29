#include "OBBComponent.h"
#include "../CoreType/Quaternion.h"
#include "../Manager/CollisionManager.h"
#include "../CoreType/GameObject.h"

OBBComponent::OBBComponent(CollisionManager& _collManager, GameObject& _owner, const VECTOR _center,
	const VECTOR _size, const ColliderTag _tag, const bool _isTrigger, const bool _isStatic)
	:owner(_owner), collisionManager(_collManager)
{
	priority = 3;

	size = _size;
	firstCenter = _center;
	tag = _tag;
	isTrigger = _isTrigger;
	isStatic = _isStatic;

	//回転行列
	MATRIX matrix = QuaternionToMatrix(owner.GetRotation());

	//中心座標をオーナーに追従させる
	center = VAdd(owner.GetPosition(), VTransformSR(firstCenter, matrix));

	//3軸に回転を加える
	normDirect[0] = VNorm(VTransformSR(vecX, matrix));
	normDirect[1] = VNorm(VTransformSR(vecY, matrix));
	normDirect[2] = VNorm(VTransformSR(vecZ, matrix));
	canHit = true;
}

OBBComponent::~OBBComponent()
{
	collisionManager.Unregister(this);
}

void OBBComponent::Update(const float _gameSpeed)
{
	//回転行列
	MATRIX matrix = QuaternionToMatrix(owner.GetRotation());

	//中心座標をオーナーに追従させる
	center = VAdd(owner.GetPosition(), VTransformSR(firstCenter, matrix));

	//3軸に回転を加える
	normDirect[0] = VNorm(VTransformSR(vecX, matrix));
	normDirect[1] = VNorm(VTransformSR(vecY, matrix));
	normDirect[2] = VNorm(VTransformSR(vecZ, matrix));

	//1フレーム遅延させて登録する
	if (!isRegister)
	{
		isRegister = true;
		collisionManager.Register(this);
	}
}

void OBBComponent::Draw()
{
#if 0
	if (!canHit)
		return;
	//判定の描画
	VECTOR length1_1 = VScale(normDirect[0], size.x);
	VECTOR length1_2 = VScale(normDirect[1], size.y);
	VECTOR length1_3 = VScale(normDirect[2], size.z);

	VECTOR length2_1 = VScale(VScale(normDirect[0], size.x), -1);
	VECTOR length2_2 = VScale(VScale(normDirect[1], size.y), -1);
	VECTOR length2_3 = VScale(VScale(normDirect[2], size.z), -1);


	DrawLine3D(VAdd(center, VAdd(length1_1, VAdd(length1_2, length1_3))), VAdd(center, VAdd(length2_1, VAdd(length1_2, length1_3))), GetColor(0, 255, 0));
	DrawLine3D(VAdd(center, VAdd(length1_1, VAdd(length1_2, length1_3))), VAdd(center, VAdd(length1_1, VAdd(length2_2, length1_3))), GetColor(0, 255, 0));
	DrawLine3D(VAdd(center, VAdd(length1_1, VAdd(length1_2, length1_3))), VAdd(center, VAdd(length1_1, VAdd(length1_2, length2_3))), GetColor(0, 255, 0));
	DrawLine3D(VAdd(center, VAdd(length2_1, VAdd(length2_2, length2_3))), VAdd(center, VAdd(length1_1, VAdd(length2_2, length2_3))), GetColor(0, 255, 0));
	DrawLine3D(VAdd(center, VAdd(length2_1, VAdd(length2_2, length2_3))), VAdd(center, VAdd(length2_1, VAdd(length1_2, length2_3))), GetColor(0, 255, 0));
	DrawLine3D(VAdd(center, VAdd(length2_1, VAdd(length2_2, length2_3))), VAdd(center, VAdd(length2_1, VAdd(length2_2, length1_3))), GetColor(0, 255, 0));

	DrawLine3D(VAdd(center, VAdd(length1_1, VAdd(length2_2, length2_3))), VAdd(center, VAdd(length1_1, VAdd(length2_2, length1_3))), GetColor(0, 255, 0));
	DrawLine3D(VAdd(center, VAdd(length1_1, VAdd(length1_2, length2_3))), VAdd(center, VAdd(length2_1, VAdd(length1_2, length2_3))), GetColor(0, 255, 0));
	DrawLine3D(VAdd(center, VAdd(length1_1, VAdd(length2_2, length2_3))), VAdd(center, VAdd(length1_1, VAdd(length1_2, length2_3))), GetColor(0, 255, 0));
	DrawLine3D(VAdd(center, VAdd(length2_1, VAdd(length1_2, length1_3))), VAdd(center, VAdd(length2_1, VAdd(length1_2, length2_3))), GetColor(0, 255, 0));
	DrawLine3D(VAdd(center, VAdd(length2_1, VAdd(length1_2, length1_3))), VAdd(center, VAdd(length2_1, VAdd(length2_2, length1_3))), GetColor(0, 255, 0));
	DrawLine3D(VAdd(center, VAdd(length2_1, VAdd(length2_2, length1_3))), VAdd(center, VAdd(length1_1, VAdd(length2_2, length1_3))), GetColor(0, 255, 0));

#endif
}

void OBBComponent::OnCollisionEnter(OBBComponent& _other)
{
	//オーナーの関数を呼び出す
	owner.OnCollisionEnter(_other);
}

void OBBComponent::OnCollisionStay(OBBComponent& _other)
{
	//オーナーの関数を呼び出す
	owner.OnCollisionStay(_other);
}

void OBBComponent::OnCollisionExit(OBBComponent& _other)
{
	//オーナーの関数を呼び出す
	owner.OnCollisionExit(_other);
}

void OBBComponent::OnTriggerEnter(OBBComponent& _other)
{
	//オーナーの関数を呼び出す
	owner.OnTriggerEnter(_other);
}

void OBBComponent::OnTriggerStay(OBBComponent& _other)
{
	//オーナーの関数を呼び出す
	owner.OnTriggerStay(_other);
}

void OBBComponent::OnTriggerExit(OBBComponent& _other)
{
	//オーナーの関数を呼び出す
	owner.OnTriggerExit(_other);
}

bool IntersectOBB(OBBComponent& _a, OBBComponent& _b, CollisionInfo& _info)
{
	const VECTOR aNormDirect0 = _a.GetNormDirect(0);
	const VECTOR aNormDirect1 = _a.GetNormDirect(1);
	const VECTOR aNormDirect2 = _a.GetNormDirect(2);

	const VECTOR bNormDirect0 = _b.GetNormDirect(0);
	const VECTOR bNormDirect1 = _b.GetNormDirect(1);
	const VECTOR bNormDirect2 = _b.GetNormDirect(2);
	const VECTOR aSize = _a.GetSize();

	const VECTOR bSize = _b.GetSize();

	const VECTOR aLength1 = VScale(aNormDirect0, aSize.x);
	const VECTOR aLength2 = VScale(aNormDirect1, aSize.y);
	const VECTOR aLength3 = VScale(aNormDirect2, aSize.z);

	const VECTOR bLength1 = VScale(bNormDirect0, bSize.x);
	const VECTOR bLength2 = VScale(bNormDirect1, bSize.y);
	const VECTOR bLength3 = VScale(bNormDirect2, bSize.z);

	const VECTOR interval = VSub(_a.GetCenter(), _b.GetCenter());

	//一番浅く重なっている軸
	float minOverlap = FLT_MAX;
	//押し出すベクトル
	VECTOR axis = VGet(0.0f, 0.0f, 0.0f);

	//分離軸：a.mNormDirect[0]
	float rA = aSize.x;
	float rB = GetLenSegSize(aNormDirect0, bLength1, bLength2, bLength3);
	float l = fabs(VDot(interval, aNormDirect0));
	float overlap = (rA + rB) - l;
	if (overlap < 0)
		return false;
	SetMinOverlap(minOverlap, overlap, axis, aNormDirect0);
	//分離軸：a.mNormDirect[1]
	rA = aSize.y;
	rB = GetLenSegSize(aNormDirect1, bLength1, bLength2, bLength3);
	l = fabs(VDot(interval, aNormDirect1));
	overlap = (rA + rB) - l;
	if (overlap < 0)
		return false;
	SetMinOverlap(minOverlap, overlap, axis, aNormDirect1);
	//分離軸：a.mNormDirect[2]
	rA = aSize.z;
	rB = GetLenSegSize(aNormDirect2, bLength1, bLength2, bLength3);
	l = fabs(VDot(interval, aNormDirect2));
	overlap = (rA + rB) - l;
	if (overlap < 0)
		return false;
	SetMinOverlap(minOverlap, overlap, axis, aNormDirect2);
	//分離軸：b.mNormDirect[0]
	rA = GetLenSegSize(bNormDirect0, aLength1, aLength2, aLength3);
	rB = bSize.x;
	l = fabs(VDot(interval, bNormDirect0));
	overlap = (rA + rB) - l;
	if (overlap < 0)
		return false;
	SetMinOverlap(minOverlap, overlap, axis, bNormDirect0);
	//分離軸：b.mNormDirect[1]
	rA = GetLenSegSize(bNormDirect1, aLength1, aLength2, aLength3);
	rB = bSize.y;
	l = fabs(VDot(interval, bNormDirect1));
	overlap = (rA + rB) - l;
	if (overlap < 0)
		return false;
	SetMinOverlap(minOverlap, overlap, axis, bNormDirect1);
	//分離軸：b.mNormDirect[2]
	rA = GetLenSegSize(bNormDirect2, aLength1, aLength2, aLength3);
	rB = bSize.z;
	l = fabs(VDot(interval, bNormDirect2));
	overlap = (rA + rB) - l;
	if (overlap < 0)
		return false;
	SetMinOverlap(minOverlap, overlap, axis, bNormDirect2);
	//分離軸：外積(a.mNormDirect[0],b.mNormDirect[0])
	VECTOR cross;
	cross = VCross(aNormDirect0, bNormDirect0);
	if (VSquareSize(cross) < 1e-8f)
	{
		// 平行なので無効軸
	}
	else
	{
		cross = VNorm(cross);
		rA = GetLenSegSize(cross, aLength2, aLength3);
		rB = GetLenSegSize(cross, bLength2, bLength3);
		l = fabs(VDot(interval, cross));
		overlap = (rA + rB) - l;
		if (overlap < 0)
			return false;
		SetMinOverlap(minOverlap, overlap, axis, cross);
	}
	//分離軸：外積(a.mNormDirect[0],b.mNormDirect[1])
	cross = VCross(aNormDirect0, bNormDirect1);
	if (VSquareSize(cross) < 1e-8f)
	{
		// 平行なので無効軸
	}
	else
	{
		cross = VNorm(cross);
		rA = GetLenSegSize(cross, aLength2, aLength3);
		rB = GetLenSegSize(cross, bLength1, bLength3);
		l = fabs(VDot(interval, cross));
		overlap = (rA + rB) - l;
		if (overlap < 0)
			return false;
		SetMinOverlap(minOverlap, overlap, axis, cross);
	}
	//分離軸：外積(a.mNormDirect[0],b.mNormDirect[2])
	cross = VCross(aNormDirect0, bNormDirect2);
	if (VSquareSize(cross) < 1e-8f)
	{
		// 平行なので無効軸
	}
	else
	{
		cross = VNorm(cross);
		rA = GetLenSegSize(cross, aLength2, aLength3);
		rB = GetLenSegSize(cross, bLength1, bLength2);
		l = fabs(VDot(interval, cross));
		overlap = (rA + rB) - l;
		if (overlap < 0)
			return false;
		SetMinOverlap(minOverlap, overlap, axis, cross);
	}
	//分離軸：外積(a.mNormDirect[1],b.mNormDirect[0])
	cross = VCross(aNormDirect1, bNormDirect0);
	if (VSquareSize(cross) < 1e-8f)
	{
		// 平行なので無効軸
	}
	else
	{
		cross = VNorm(cross);
		rA = GetLenSegSize(cross, aLength1, aLength3);
		rB = GetLenSegSize(cross, bLength2, bLength3);
		l = fabs(VDot(interval, cross));
		overlap = (rA + rB) - l;
		if (overlap < 0)
			return false;
		SetMinOverlap(minOverlap, overlap, axis, cross);
	}
	//分離軸：外積(a.mNormDirect[1],b.mNormDirect[1])
	cross = VCross(aNormDirect1, bNormDirect1);
	if (VSquareSize(cross) < 1e-8f)
	{
		// 平行なので無効軸
	}
	else
	{
		cross = VNorm(cross);
		rA = GetLenSegSize(cross, aLength1, aLength3);
		rB = GetLenSegSize(cross, bLength1, bLength3);
		l = fabs(VDot(interval, cross));
		overlap = (rA + rB) - l;
		if (overlap < 0)
			return false;
		SetMinOverlap(minOverlap, overlap, axis, cross);
	}
	//分離軸：外積(a.mNormDirect[1],b.mNormDirect[2])
	cross = VCross(aNormDirect1, bNormDirect2);
	if (VSquareSize(cross) < 1e-8f)
	{
		// 平行なので無効軸
	}
	else
	{
		cross = VNorm(cross);
		rA = GetLenSegSize(cross, aLength1, aLength3);
		rB = GetLenSegSize(cross, bLength1, bLength2);
		l = fabs(VDot(interval, cross));
		overlap = (rA + rB) - l;
		if (overlap < 0)
			return false;
		SetMinOverlap(minOverlap, overlap, axis, cross);
	}
	//分離軸：外積(a.mNormDirect[2],b.mNormDirect[0])
	cross = VCross(aNormDirect2, bNormDirect0);
	if (VSquareSize(cross) < 1e-8f)
	{
		// 平行なので無効軸
	}
	else
	{
		cross = VNorm(cross);
		rA = GetLenSegSize(cross, aLength1, aLength2);
		rB = GetLenSegSize(cross, bLength2, bLength3);
		l = fabs(VDot(interval, cross));
		overlap = (rA + rB) - l;
		if (overlap < 0)
			return false;
		SetMinOverlap(minOverlap, overlap, axis, cross);
	}
	//分離軸：外積(a.mNormDirect[2],b.mNormDirect[1])
	cross = VCross(aNormDirect2, bNormDirect1);
	if (VSquareSize(cross) < 1e-8f)
	{
		// 平行なので無効軸
	}
	else
	{
		cross = VNorm(cross);
		rA = GetLenSegSize(cross, aLength1, aLength2);
		rB = GetLenSegSize(cross, bLength1, bLength3);
		l = fabs(VDot(interval, cross));
		overlap = (rA + rB) - l;
		if (overlap < 0)
			return false;
		SetMinOverlap(minOverlap, overlap, axis, cross);
	}
	//分離軸：外積(a.mNormDirect[2],b.mNormDirect[2])
	cross = VCross(aNormDirect2, bNormDirect2);
	if (VSquareSize(cross) < 1e-8f)
	{
		// 平行なので無効軸
	}
	else
	{
		cross = VNorm(cross);
		rA = GetLenSegSize(cross, aLength1, aLength2);
		rB = GetLenSegSize(cross, bLength1, bLength2);
		l = fabs(VDot(interval, cross));
		overlap = (rA + rB) - l;
		if (overlap < 0)
			return false;
		SetMinOverlap(minOverlap, overlap, axis, cross);
	}

	VECTOR normAxis = VNorm(axis);
	
	//ベクトルの向きを_aから_bに揃える
	if (VDot(normAxis, VSub(_b.GetCenter(), _a.GetCenter())) < 0.0f)
		normAxis = VScale(normAxis, -1);
	
	//押し出すベクトル
	VECTOR addPos = VScale(normAxis, minOverlap);
	
	if (VSquareSize(addPos) < 1e-8f)
	{
		VECTOR fallback = VSub(_b.GetCenter(), _a.GetCenter());
		if (VSquareSize(fallback) < 1e-6f)
		{
			fallback = aNormDirect1;
		}
	
		normAxis = VNorm(fallback);
	
		addPos = VScale(VNorm(fallback), minOverlap);
	}
	
	//軸を渡す
	_info.axis = normAxis;
	//値を渡す
	_info.penetration = minOverlap;

	return true;
}

float GetLenSegSize(const VECTOR _sep, const VECTOR _e1, const VECTOR _e2, const VECTOR _e3)
{
	float r1 = fabs(VDot(_sep, _e1));
	float r2 = fabs(VDot(_sep, _e2));
	float r3 = fabs(VDot(_sep, _e3));
	return r1 + r2 + r3;
}
float GetLenSegSize(const VECTOR _sep, const VECTOR _e1, const VECTOR _e2)
{
	float r1 = fabs(VDot(_sep, _e1));
	float r2 = fabs(VDot(_sep, _e2));
	return r1 + r2;
}

void SetMinOverlap(float& _minOverlap, float _overlap, VECTOR& _axis, VECTOR _separatingAxis)
{
	const float eps = 1e-4f;

	//無効な軸は使わない
	if (VSquareSize(_separatingAxis) < 1e-8f)
	{
		return;
	}

	//overlapのほうが小さい場合
	if (_overlap < _minOverlap - eps)
	{
		_minOverlap = _overlap;
		_axis = _separatingAxis;
	}
	//ほぼ同じの場合
	else if (fabs(_overlap - _minOverlap) < eps)
	{
		//(Y成分が小さいほうを優先)
		if (fabs(_separatingAxis.y) < fabs(_axis.y))
		{
			_axis = _separatingAxis;
		}
	}
}
