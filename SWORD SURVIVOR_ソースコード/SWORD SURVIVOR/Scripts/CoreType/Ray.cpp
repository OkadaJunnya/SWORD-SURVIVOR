#include "Ray.h"
#include <algorithm>

bool IntersectRayOBB(Ray& _ray, OBBComponent& _obb, float& _dis)
{
    float disMin = 0.0f;
    float disMax = 100000.0f;

    //Rayの始点から見たOBB中心の位置ベクトル
    VECTOR p = VSub(_obb.GetCenter(), _ray.origin);

    VECTOR obbSize = _obb.GetSize();

    float size[3] = { obbSize.x, obbSize.y, obbSize.z };

    for (int i = 0; i < 3; i++)
    {
        //pをOBBの軸方向に投影
        float e = VDot(_obb.GetNormDirect(i), p);
        //Rayの進む方向をOBBの軸方向に投影
        float f = VDot(_obb.GetNormDirect(i), _ray.dir);

        if (fabs(f) > 0.0001f)
        {
            //RayがOBBの軸方向の2つの面に到達する距離を求める
            float t1 = (e + size[i]) / f;
            float t2 = (e - size[i]) / f;

            if (t1 > t2)
            {
                std::swap(t1, t2);
            }

            if (t1 > disMin)
            {
                disMin = t1;
            }
            if (t2 < disMax)
            {
                disMax = t2;
            }
            if (disMin > disMax)
            {
                return false;
            }
        }
        else
        {
            if (-e - size[i] > 0.0f || -e + size[i] < 0.0f)
            {
                return false;
            }
        }
    }

    _dis = disMin;
    return true;
}

bool RaycastOBB(Ray& _ray, OBBComponent& _obb, const float _maxDistance, float& _outDis)
{
    float dis;

    if (!IntersectRayOBB(_ray, _obb, dis))
    {
        return false;
    }

    //Rayの前方向でないならfalse
    if (dis < 0.0f)
    {
        return false;
    }

    //長さ制限
    if (dis > _maxDistance)
    {
        return false;
    }

    _outDis = dis;
    return true;
}
