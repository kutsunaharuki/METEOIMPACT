#include "stdafx.h"
#include "Game.h"
#include "Player.h"
#include "GameCamera.h"
#include "Stage01.h"
#include "StaminaUI.h"
#include "HPUI.h"
#include "Result.h"
#include "Rock.h"
#include "SoundManager.h"
#include "GameClear.h"
#include "Load.h"
#include "GameOver.h"


Game::~Game()
{
	DeleteGO(m_player);
	DeleteGO(m_gameCamera);
	DeleteGO(m_skyCube);
	for (int i = 0; i < _countof(StageInfoMations); i++)
	{
		DeleteGO(FindGO<Stage01>(StageInfoMations[i].stageObjectName.c_str()));
	}

	//DeleteGO(m_stage);
	DeleteGO(m_hp);
	DeleteGO(m_staminaUI);
	for (int i = 0; i < _countof(RockInfoMations); i++)
	{
		DeleteGO(FindGO<Rock>(RockInfoMations[i].objectName.c_str()));
	}
	//DeleteGO(m_rock);
}

bool Game::Start()
{
	//Rockのオブジェクトを作成する。
	//m_rock = NewGO<Rock>(0, "rock");

	//Staminaのオブジェクトを作成する。
	m_staminaUI = NewGO<StaminaUI>(0, "staminaUI");

	//Playerのオブジェクトを作成する。
	m_player = NewGO<Player>(0, "player");

	//SkyCubeのオブジェクトを作成する。
	m_skyCube = NewGO<SkyCube>(0, "skyCube");
	
	//GameCameraのオブジェクトを作成する。
	m_gameCamera = NewGO<GameCamera>(0, "gameCamera");

	//HPbarのオブジェクトを作成する。
	m_hp = NewGO<HPUI>(0, "hpui");

	//Stage01のオブジェクトを作成する。
	//m_stage = NewGO<Stage01>(0, "stage");

	for (int i = 0; i < enStage_Num; i++)
	{
		m_stages[i] = NewGO<Stage01>(0, StageInfoMations[i].stageObjectName.c_str());
		m_stages[i]->m_pos = StageInfoMations[i].StagePosition;
	}

	SoundManager* sound = FindGO<SoundManager>("soundManager");
	m_gameBGM = sound->PlayingSound(Sound::enSound_GameBGM, true, 4.0f);

	//値を変えると環境光(明かり)を変更可。
	g_renderingEngine->SetAmbientByIBLTexture(m_skyCube->GetTextureFilePath(), 1.3f);
	
	//カスケードシャドウのエリア率の設定。
	g_renderingEngine->SetCascadeNearAreaRates(0.01f, 0.1f, 0.5f);

	//ランダム制を上げるもの。
	srand(time(nullptr));
	
	m_player = FindGO<Player>("player");
	
	return true;
}

void Game::Update()
{
	//時間制限のテキスト準備。
	int minute = (int)m_timer / 60;
	int seconds = (int)m_timer % 60;
	m_timer -= g_gameTime->GetFrameDeltaTime();

	//制限時間。
	wchar_t timertext[256];
	swprintf_s(timertext, 256, L"%02d:%02d", minute, seconds);
	//文字の設定。
	m_timerRender.SetText(timertext);
	//文字の座標。
	m_timerRender.SetPosition(m_pos);
	//文字の大きさ。
	m_timerRender.SetScale(1.8f);

	//0~9までの数をランダム表記するやつ。
	wchar_t fontText[256];
	swprintf_s(fontText, 256, L"%1d", rockIndex);
	m_IndexFontRender.SetText(fontText);
	m_IndexFontRender.SetPosition({ -300.0f,200.0f,0.0f });
	m_IndexFontRender.SetScale(2.0f);


	m_spawnTimer += g_gameTime->GetFrameDeltaTime();

	//4秒後に出す処理。
	if (m_spawnTimer >= 4.0f)
	{
		//ランダムなインデックスを選ぶ。
		rockIndex = rand() % enROCK_Num;
		m_rock[rockIndex] = NewGO<Rock>(0, RockInfoMations[rockIndex].objectName.c_str());
		m_rock[rockIndex]->m_position = RockInfoMations[rockIndex].RockPosition;
		//タイマーをリセット。
		m_spawnTimer = 0.0f;
	}

		if (m_isStageDeth == true)
		{
			m_stageSpawnTimer += g_gameTime->GetFrameDeltaTime();

			if (m_stageSpawnTimer >= 2.0f)
			{
				m_stages[m_locationMemoryVariable] = NewGO<Stage01>(0, StageInfoMations[m_locationMemoryVariable].stageObjectName.c_str());
				m_stages[m_locationMemoryVariable]->m_pos = StageInfoMations[m_locationMemoryVariable].StagePosition;
				m_stageSpawnTimer = 0.0f;
				m_isStageDeth = false;
			}
		}

	if (m_timer <= 0.0f) {
		m_gameClear = NewGO<GameClear>(0, "gameClear");
		SoundManager* sound = FindGO<SoundManager>("soundManager");
		m_gameClearSe = sound->PlayingSound(Sound::enSound_GameClearSe, false, 4.0f);
		DeleteGO(m_gameBGM);
		DeleteGO(this);
	}

	if (m_player->m_position.y <= -100.0f) {
		auto m_gameOver = NewGO<GameOver>(0, "gameOver");
		SoundManager* sound = FindGO<SoundManager>("soundManager");
		m_gameOverSe = sound->PlayingSound(Sound::enSound_GameOverSe, false, 4.0f);
		DeleteGO(m_gameBGM);
		DeleteGO(this);
	}

	if (m_player->hp == 0) {
		auto m_gameOver = NewGO<GameOver>(0, "gameOver");
		SoundManager* sound = FindGO<SoundManager>("soundManager");
		m_gameOverSe = sound->PlayingSound(Sound::enSound_GameOverSe, false, 4.0f);
		DeleteGO(m_gameBGM);
		DeleteGO(this);
	}
}
void Game::Render(RenderContext& rc)
{
	m_timerRender.Draw(rc);
	//m_player->m_dashStamina.Draw(rc);
	//m_IndexFontRender.Draw(rc);
}