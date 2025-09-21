#include "stdafx.h"
#include "Rock.h"
#include "Stage01.h"
#include "Player.h"
#include "HPUI.h"
#include "Game.h"
#include "Result.h"
#include "RockManager.h"
#include "GameOver.h"
#include "SoundManager.h"
#include "Title.h"
#include <time.h>//ランダム性が上がるヘッダー。

using namespace std;
namespace
{
	const float OUT_ROCK = 190.0f;
	const char* FAIL_PATH_1 = "Assets/modelData/Rocks.tkm";
}

Rock::Rock()
{
	//m_rockRender.SetPosition();
	m_isActive = true;
	m_rockRender.Update();
}

Rock::~Rock()
{

}

bool Rock::Start()
{
	m_rockRender.Init(FAIL_PATH_1);
	m_player      = FindGO<Player>("player");
	m_game        = FindGO<Game>   ("game");
	m_rockManager = FindGO<RockManager>("rockManager");
	for (int i = 0; i < _countof(StageInfoMations); i++)
	{
		m_stages[i] = FindGO<Stage01>(StageInfoMations[i].stageObjectName.c_str());
	}
	//m_position = m_spawnRockPos[rockIndex];
	m_rockRender.SetPosition(m_position);
	return true;
}

void Rock::Update()
{
	/*wchar_t pText[256];
	swprintf_s(pText, 256, L"X=%.1f,Y=%.1f,Z=%.1f", m_position.x,m_position.y,m_position.z);
	m_rockFontRender.SetText(pText);
	m_rockFontRender.SetPosition({ -300.0f,350.0f,0.0f });
	m_rockFontRender.SetScale(2.0f);*/

	//プレイヤーに向かってのベクトル。
	//最初に出現する岩がプレイヤーに向かうベクトル。
	Vector3 diff = m_position - m_player->m_position;

	if (diff.Length() <= OUT_ROCK) {
		m_player->Damage();
		SoundManager* sound = FindGO<SoundManager>("soundManager");
		m_rockSe = sound->PlayingSound(Sound::enSound_RockSe, false, 2.0f);
		m_DamageSe = sound->PlayingSound(Sound::enSound_DamageSe, false, 3.2f);
		DeleteGO(this);
	}

	const float groundY = 0.0f;
	if (m_position.y <= groundY)
	{
		DeleteGO(this);
	}

	for (int i = 0; i < m_stages.size(); i++)
	{
		if (m_stages[i] != nullptr)
		{
			Vector3 diff = m_position - m_stages[i]->m_pos;

			if (diff.Length() <= 80.0f)
			{
				m_game->m_locationMemoryVariable = i;
				SoundManager* sound = FindGO<SoundManager>("soundManager");
				m_StageBreakSe = sound->PlayingSound(Sound::enSound_StageBreak, false, 3.0f);
				m_game->m_isStageDeth = true;
				DeleteGO(m_stages[i]);
				DeleteGO(this);
			}
		}
	}

	//ステージに向かってのベクトル。
	//Vector3 m_diff = m_position - m_stage->m_pos;
	
	

	//移動処理。
	Move();
	//モデルの位置更新。
	//m_rockRender.SetPosition(m_position);
	//絵描きさんの更新処理。
	m_rockRender.Update();
}


void Rock::Move()
{
	//重力。
	const float gravity     = -340.0f;
	const float m_deltaTime = 1.0f / 60.0f;

	//重力加速度を計算。
	m_moveSpeed.y += gravity * m_deltaTime;

	//位置を更新。
	m_position += m_moveSpeed * m_deltaTime;
	m_rockRender.SetPosition(m_position);
}

void Rock::Render(RenderContext& rc)
{
	m_rockRender.Draw(rc);
	//m_rockFontRender.Draw(rc);
}