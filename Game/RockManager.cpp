#include "stdafx.h"
#include "RockManager.h"
#include "Rock.h"
#include "Player.h"
#include "Stage01.h"

RockManager::RockManager()
{

}

//終了。
RockManager::~RockManager()
{
	//岩プールの岩を全て削除。
	//autoは自動推論を行う、それで自動的にrをRock*型にしてくれる。
	for (auto r : m_rockPool)
	{
		DeleteGO(this);
	}
	//これでプールの中身を空にする。
	m_rockPool.clear();
}

//開始。
bool RockManager::Start()
{
	//ここでプールに入れる数を決める。
	//岩を出す数を指定する。
	InitRockPool(9);
	return true;
}

//岩プールの初期化。
void RockManager::InitRockPool(int PoolSize)
{
	for (int i = 0; i < PoolSize; i++)
	{
		auto r = NewGO<Rock>(0, "rock");
		r->Deactivate();            //仮想的な非表示メソッド。
		m_rockPool.push_back(r);    //プールに追加。
	}
}

void RockManager::Update()
{
	//経過時間を加算。
	m_spwanTimer += g_gameTime->GetFrameDeltaTime();

	//0.5秒ごとに岩を出す。
	if (m_spwanTimer >= 0.5f)
	{
		auto rock = GetInactiveRock();
		//もし非アクティブな岩がいたら
		if (rock)
		{
			//非アクティブな岩の中からアクティブにする。
			rock->Activate();
			//m_isActive = true;//アクティブフラグを立てる。
			m_rockCount++;
		}
		m_spwanTimer = 0.0f;//タイマーをリセット。
	}
}

//非アクティブな岩を取得。
Rock* RockManager::GetInactiveRock()
{
	//岩プールを走査。
	for (auto rock : m_rockPool)
	{
		//if (!rock->isActive) return rock;//非アクティブな岩を返す。
	}
	return nullptr;//全員出撃なら無し。
}

