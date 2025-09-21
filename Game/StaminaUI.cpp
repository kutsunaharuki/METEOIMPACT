#include "stdafx.h"
#include "StaminaUI.h"
#include "Player.h"

//ストラクチャ型/構造体は、複数の変数(メンバ)をひとまとめにして扱える型。
//struct Vertex {
//	Vector3 m_pos;
//	Vector2 m_uv;
//};

namespace
{
	const char* UIFAIL_PATH_1 = "Assets/Sprite/Stamin0.dds";
	//const char* UIFAIL_PATH_2 = "Assets/Sprite/SutaminaFrame.dds";
	
	//円周率。
	//const float Pi = 3.14f;

	//半径。
	//float r = 50.0f;

	//弧の長さを出すためもの。
	//float R = 2.0f;

	//弧の長さ。
	//float L = 2 * Pi * R;
	//const float maxStamina = L;

	//弧の面積。
	//float S = 1 / 2 * L * r;
	//Vector3 m_S = Vector3(L, r, 1.0f);
}

bool StaminaUI::Start()
{
	//スタミナのゲージ設定。
	m_staminaRender.Init(UIFAIL_PATH_1, 2000.0f,80.0f);
	m_staminaRender.SetPosition(m_position);
	m_staminaRender.SetScale(m_scale);
	m_staminaRender.SetPivot(m_pivot);
	//m_staminaRender.SetScale(m_S);

	//r = 50.0f;
	//L = 2 * Pi * r;

	m_player=FindGO<Player>("player");
	return true;
}

void StaminaUI::Update()
{
	if (m_player->isDash = true)
	{
		m_staminaRender.SetScale(Vector3(m_player->stamin / 200.0f, 0.3f, 0.0f));
		m_staminaRender.Update();
		return;
	}
	m_staminaRender.Update();

	//m_staminaFrameRender.Update();
	
	//スタミナの割合。
	//float staminaRatio = currentStamina / maxStamina;

	////円の面積。
	//float area = Pi * r * r;
	//
	////円周(360°)のうちどれだけ表示するか。
	//float angle = 360.0f * staminaRatio;
}

void StaminaUI::Render(RenderContext& rc)
{
	//スタミナバーの描画。
	m_staminaRender.Draw(rc);

	//スタミナが増減しているかの確認。
	//m_dashStamina.Draw(rc);
}