#include "stdafx.h"
#include "HPUI.h"
#include "Player.h"
#include "SoundManager.h"

namespace
{
	const char* HPFAIL_PATH_1 = "Assets/Sprite/HPBar.dds";
	const char* HPFAIL_PATH_2 = "Assets/Sprite/hpFrame.dds";
}

bool HPUI::Start()
{
	//Hpバーの設定。
	m_hpRender.Init(HPFAIL_PATH_1, wide, height);                       //横幅(w),高さ(h)に設定。
	m_hpRender.SetScale(m_scale);                                       //大きさ。
	m_hpRender.SetPosition(m_position);                                 //座標。
	m_hpRender.SetPivot(m_pivot);                                       //HPの原点変更。

	//Hpフレームの設定。
	m_hpFrameRender.Init(HPFAIL_PATH_2, wide, height);                   //横幅,高さ。
	//m_hpFrameRender.SetScale(m_scale2);                                //大きさ。
	//m_hpFrameRender.SetPosition(m_pos);                                //座標。

	m_player = FindGO<Player>("player");
	
	return true;
}

void HPUI::Update()
{
	int hp    = m_player->GetHP();
	int maxHp = m_player->GetMaxHP();

	float total   = (float)hp / (float)maxHp;
	Vector3 scale = { 0.45f,1.0f,0.5f };
	scale.x      *= total;
	m_hpRender.SetScale(scale);
	m_hpRender.Update();

	//m_hpRender.SetScale({ total,1.0f,1.0f });
	//m_hpFrameRender.Update();
}


void HPUI::Render(RenderContext& rc)
{
	//HPバーの描画。
	m_hpRender.Draw(rc);
	//HPフレームの描画。
	//m_hpFrameRender.Draw(rc);
}