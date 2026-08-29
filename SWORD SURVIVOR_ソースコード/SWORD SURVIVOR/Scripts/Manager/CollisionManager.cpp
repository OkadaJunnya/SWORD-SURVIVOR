#include "CollisionManager.h"
#include <cstddef>

void CollisionManager::Register(OBBComponent* _obb)
{
    obbAddQueue.emplace_back(_obb);
}

void CollisionManager::Unregister(OBBComponent* _obb)
{
    obbRemoveQueue.emplace_back(_obb);
}

void CollisionManager::Update()
{
    RemoveOBB();
    AddOBB();

    //事前に空にしておく
    currentPairs.clear();
    contacts.clear();

    for (size_t i = 0; i < obbs.size(); i++)
    {
        for (size_t j = i + 1; j < obbs.size(); j++)
        {
            OBBComponent* a = obbs[i];
            OBBComponent* b = obbs[j];

            //お互いがヒット可能か、またはお互いのタグマスクに含まれているかを調べる
            if ((!a->GetCanHit() || !b->GetCanHit()) || (a->ContainsTagMask(b->GetTag()) ||
                b->ContainsTagMask(a->GetTag())))
            {
                continue;
            }

            CollisionInfo info;

            //衝突を判定する
            if (IntersectOBB(*a, *b, info))
            {
                currentPairs.insert(MakePair(a, b));

                info.a = a;
                info.b = b;

                //接触時の情報を保存
                contacts.emplace_back(info);
            }
        }
    }

    for (const auto& p : currentPairs)
    {
        if (prevPairs.count(p) == 0)
        {
            //ペアのヒット時処理を呼び出す
            OnOBBEnter(p);
        }
        else
        {
            //ペアのヒット中処理を呼び出す
            OnOBBStay(p);
        }
    }

    for (const auto& p : prevPairs)
    {
        if (currentPairs.count(p) == 0)
        {
            //ペアのヒットがヒットが離れたときの処理を呼び出す
            OnOBBExit(p);
        }
    }

    //prevPairsにnowPairsを渡す
    prevPairs = currentPairs;

    RemoveOBB();
    AddOBB();
}

CollisionManager::Pair CollisionManager::MakePair(OBBComponent* _a, OBBComponent* _b)
{
    //順序の正規化を行う
    return _a < _b ? Pair{ _a,_b } : Pair{ _b,_a };
}

void CollisionManager::OnOBBEnter(const Pair& _p)
{
    //どちらかのトリガーがtrueなら
    if (_p.first->GetTrigger() || _p.second->GetTrigger())
    {
        //トリガーヒット処理を呼び出す
        _p.first->OnTriggerEnter(*_p.second);
        _p.second->OnTriggerEnter(*_p.first);
    }
    else 
    {
        //ヒット処理を呼び出す
        _p.first->OnCollisionEnter(*_p.second);
        _p.second->OnCollisionEnter(*_p.first);
    }
}

void CollisionManager::OnOBBStay(const Pair& _p)
{
    //どちらかのトリガーがtrueなら
    if (_p.first->GetTrigger() || _p.second->GetTrigger())
    {
        //トリガーヒット処理を呼び出す
        _p.first->OnTriggerStay(*_p.second);
        _p.second->OnTriggerStay(*_p.first);
    }
    else
    {
        //ヒット処理を呼び出す
        _p.first->OnCollisionStay(*_p.second);
        _p.second->OnCollisionStay(*_p.first);
    }
}

void CollisionManager::OnOBBExit(const Pair& _p)
{
    //どちらかのトリガーがtrueなら
    if (_p.first->GetTrigger() || _p.second->GetTrigger())
    {
        //トリガーヒット処理を呼び出す
        _p.first->OnTriggerExit(*_p.second);
        _p.second->OnTriggerExit(*_p.first);
    }
    else
    {
        //ヒット処理を呼び出す
        _p.first->OnCollisionExit(*_p.second);
        _p.second->OnCollisionExit(*_p.first);
    }
}

void CollisionManager::AddOBB()
{
    for (auto obb : obbAddQueue)
    {
        //追加キューのOBBを登録する
        obbs.emplace_back(obb);
    }
    obbAddQueue.clear();
}

void CollisionManager::RemoveOBB()
{
    for (auto obb : obbRemoveQueue)
    {
        //削除キューのOBBの登録を解除する
        obbs.erase(std::remove(obbs.begin(), obbs.end(), obb), obbs.end());

        // ペアからも除去
        for (auto it = prevPairs.begin(); it != prevPairs.end();)
        {
            if (it->first == obb || it->second == obb)
            {
                it = prevPairs.erase(it);
            }
            else
            {
                //削除を行わない場合のみ次へ進む
                ++it;
            }
        }
    }

    obbRemoveQueue.clear();
}
