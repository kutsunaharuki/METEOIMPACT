#include "stdafx.h"
#include "Result.h"
#include "Title.h"
#include "Game.h"

namespace
{
	const char* SPRITE_PATH_1 = "Assets/Sprite/Result.dds";
}

bool Result::Start()
{
	m_YfontRender.SetText(L"Yボタンでタイトル");
	m_YfontRender.SetPosition(m_position);
	m_YfontRender.SetScale(2.4f);
	m_resultRender.Init(SPRITE_PATH_1, 1920.0f, 1080.0f);

	return true;
}

void Result::Update()
{
	if (g_pad[0]->IsTrigger(enButtonY))//キーボード : I。コントローラー : Y。
	{
		NewGO<Title>(0, "title");
		DeleteGO(this);
	}

	switch (m_state) {
	case enState_FadeIn:
		m_currentAlpha -= 0.7f * g_gameTime->GetFrameDeltaTime();
		if (m_currentAlpha <= 0.0f)
		{
			m_currentAlpha = 0.0f;
			m_state = enState_FadeOut;
		}

		break;
	case enState_FadeOut:
		m_currentAlpha += 0.7f * g_gameTime->GetFrameDeltaTime();
		if (m_currentAlpha >= 1.0f)
		{
			m_currentAlpha = 1.0f;
			m_state = enState_FadeIn;
		}
		break;
	}
}

void Result::Render(RenderContext& rc)
{
	m_resultRender.Draw(rc);
	if (m_currentAlpha > 0.0f) {
		m_YfontRender.SetColor({ m_currentAlpha,m_currentAlpha,m_currentAlpha,1.0f });
		m_YfontRender.Draw(rc);
	}
}