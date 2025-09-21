#include "stdafx.h"
#include "Load.h"
#include "Game.h"

namespace
{
	const char* LOADFAIL_PATH1 = "Assets/Sprite/Load.dds";
}

bool Load::Start()
{
	m_loadRender.Init(LOADFAIL_PATH1, 1920.0f, 1080.0f);
	m_loadRender.Update();
	return true;
}

void Load::Update()
{
	//ロード処理の実装。
	m_loadTimer += g_gameTime->GetFrameDeltaTime();

	m_loadRender.Update();
	if (m_loadTimer > 10)
	{
		//ロードが完了したらゲームが始まるようにする。
		NewGO<Game>(0, "game");
		DeleteGO(this);
		return;
    }

	if (m_loadTimer < 1)
	{
		//ロード中の表示を行う。
		wchar_t text[256];
		swprintf_s(text, 256, L"読み込み中.");
		m_fontRender.SetText(text);
		m_fontRender.SetPosition({ 400.0f,-100.0f,0.0f });
		m_fontRender.SetScale(1.5f);
		m_fontRender.SetColor(g_vec4White);
	}
	else if (m_loadTimer < 3)
	{
		wchar_t text[256];
		swprintf_s(text, 256, L"読み込み中..");
		m_fontRender.SetText(text);
		m_fontRender.SetPosition({ 400.0f,-100.0f,0.0f });
		m_fontRender.SetScale(1.5f);
		m_fontRender.SetColor(g_vec4White);
	}
	else if (m_loadTimer < 4)
	{
		wchar_t text[256];
		swprintf_s(text, 256, L"読み込み中...");
		m_fontRender.SetText(text);
		m_fontRender.SetPosition({ 400.0f,-100.0f,0.0f });
		m_fontRender.SetScale(1.5f);
		m_fontRender.SetColor(g_vec4White);
	}
	else if (m_loadTimer < 6)
	{
		wchar_t text[256];
		swprintf_s(text, 256, L"読み込み中.");
		m_fontRender.SetText(text);
		m_fontRender.SetPosition({ 400.0f,-100.0f,0.0f });
		m_fontRender.SetScale(1.5f);
		m_fontRender.SetColor(g_vec4White);
	}
	else if (m_loadTimer < 7)
	{
		wchar_t text[256];
		swprintf_s(text, 256, L"読み込み中..");
		m_fontRender.SetText(text);
		m_fontRender.SetPosition({ 400.0f,-100.0f,0.0f });
		m_fontRender.SetScale(1.5f);
		m_fontRender.SetColor(g_vec4White);
	}
	else if (m_loadTimer < 8)
	{
		wchar_t text[256];
		swprintf_s(text, 256, L"読み込み中...");
		m_fontRender.SetText(text);
		m_fontRender.SetPosition({ 400.0f,-100.0f,0.0f });
		m_fontRender.SetScale(1.5f);
		m_fontRender.SetColor(g_vec4White);
	}
	
}

void Load::Render(RenderContext& rc)
{
	m_loadRender.Draw(rc);
	m_fontRender.Draw(rc);
}