#include "ShadowComponent.h"
#include "../CoreType/GameObject.h"

ShadowComponent::ShadowComponent(PhysicsSystem& _physiciSystem, Transform& _transform, OBBComponent* _ignoreOBB,
	const int _shadowHandle, const float _size)
	:physicsSystem(_physiciSystem), transform(_transform)
{
	priority = 5;

	ignoreOBB = _ignoreOBB;
	shadowHandle = _shadowHandle;
	size = _size;
	drawSize = size;
}

void ShadowComponent::Update(const float _gameSpeed)
{
	//オブジェクトの下方向にRayを飛ばす
	Ray ray = { transform.GetPosition(),VGet(0.0f,-1.0f,0.0f) };

	//Rayの設定
	RaycastParams params = { maxLength };
	params.ignoreOBB = ignoreOBB;
	params.tagMask = tagMask;

	//Rayの判定を行う
	RaycastHit out = physicsSystem.Raycast(ray, params);

	canDraw = out.hit;

	//Rayがヒットしたなら
	if (canDraw)
	{
		//影の描画倍率
		float shadowRatio = 2.0f;

		//サイズの倍率
		float sizeRatio = 3.0f;

		//描画座標を取得
		drawPos = out.position;

		//Rayのヒットした距離に応じてAlpha値を変える
		shadowAlpha = ((maxLength - out.dis) / maxLength) * shadowRatio;

		//Alpha値に応じて描画サイズを変える
		drawSize = size * (shadowAlpha * sizeRatio);

		//描画サイズは元のサイズを超えないようにする
		if (drawSize > size)
		{
			drawSize = size;
		}
	}
}

void ShadowComponent::Draw()
{
	//Rayがヒットしたなら
	if (canDraw)
	{
		//透過値を指定
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, (int)(shadowAlpha * 255));

		//ポリゴンの描画位置を少し上げる
		const float hight = 1.5f;
		VERTEX3D v[6];

		//ポリゴンの座標を指定
		v[0].pos = VGet(drawPos.x - drawSize, drawPos.y + hight, drawPos.z - drawSize);
		v[1].pos = VGet(drawPos.x + drawSize, drawPos.y + hight, drawPos.z - drawSize);
		v[2].pos = VGet(drawPos.x + drawSize, drawPos.y + hight, drawPos.z + drawSize);
		v[3].pos = VGet(drawPos.x - drawSize, drawPos.y + hight, drawPos.z + drawSize);
		v[4].pos = v[0].pos;
		v[5].pos = v[2].pos;

		//UV
		v[0].u = 0.0f; v[0].v = 0.0f;
		v[1].u = 1.0f; v[1].v = 0.0f;
		v[2].u = 1.0f; v[2].v = 1.0f;
		v[3].u = 0.0f; v[3].v = 1.0f;
		v[4].u = v[0].u; v[4].v = v[0].v;
		v[5].u = v[2].u; v[5].v = v[2].v;

		for (int i = 0;i < 6;i++)
		{
			v[i].dif = GetColorU8(255, 255, 255, 255);
			v[i].spc = GetColorU8(0, 0, 0, 0);
			v[i].norm = VGet(0.0f, 1.0f, 0.0f);
			v[i].su = 0.0f;
			v[i].sv = 0.0f;
		}

		//ポリゴンの描画
		DrawPolygon3D(v, 2, shadowHandle, TRUE);

		//描画モードをもとに戻す
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
}
