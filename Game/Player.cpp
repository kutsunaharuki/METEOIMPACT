#include "stdafx.h"
#include "Player.h"
#include "Rock.h"
#include "StaminaUI.h"
#include "Game.h"

namespace
{
	const char* ANIMFAIL_PATH_1 = "Assets/animData/idle.tka";
	const char* ANIMFAIL_PATH_2 = "Assets/animData/walk.tka";
	const char* ANIMFAIL_PATH_3 = "Assets/animData/jump.tka";
	const char* ANIMFAIL_PATH_4 = "Assets/animData/run.tka";
	const char* PLAYER_1        = "Assets/modelData/unityChan.tkm";
	float OUT_LENGHT            = 100.0f;
}

Player::Player()
{
	
}

bool Player::Start() {
	//falseにすると静止する。
	animationClips[enAnimationClip_Idle].Load(ANIMFAIL_PATH_1);
	animationClips[enAnimationClip_Idle].SetLoopFlag(true);
	animationClips[enAnimationClip_Walk].Load(ANIMFAIL_PATH_2);
	animationClips[enAnimationClip_Walk].SetLoopFlag(true);
	animationClips[enAnimationClip_Jump].Load(ANIMFAIL_PATH_3);
	animationClips[enAnimationClip_Jump].SetLoopFlag(false);
	animationClips[enAnimationClip_Run].Load(ANIMFAIL_PATH_4);
	animationClips[enAnimationClip_Run].SetLoopFlag(true);
	m_modelRender.Init(PLAYER_1, animationClips, enAnimationClip_Num, enModelUpAxisY);
	m_modelRender.Update();
	m_modelRender.SetRotation(m_rot);
	//キャラコンを初期化する。
	m_characterController.Init(25.0f, 75.0f, m_position);

	m_rock      = FindGO<Rock>("rock");
	m_staminaUI = FindGO<StaminaUI>("staminaUI");
	m_game      = FindGO<Game>("game");
	return true;
}

Player::~Player()
{

}

void Player::Update()
{
	Move();
	Rotation();
	PlayAnimation();
	ManageState();

	wchar_t staminText[256];
	swprintf_s(staminText, 256, L"stamina%.1f", stamin);
	m_dashStamina.SetText(staminText);
	m_dashStamina.SetPosition(m_fontPos);
	m_dashStamina.SetScale(2.0f);

	m_modelRender.Update();
}

void Player::Move()
{
	moveSpeed.x = 0.0f;
	moveSpeed.z = 0.0f;

	Vector3 stickL;
	stickL.x = g_pad[0]->GetLStickXF();
	stickL.y = g_pad[0]->GetLStickYF();

	Vector3 forward = g_camera3D->GetForward();
	Vector3 right = g_camera3D->GetRight();

	forward.y = 0.0f;
	right.y = 0.0f;

	right *= stickL.x * 420.0f;
	forward *= stickL.y * 420.0f;
	moveSpeed += right + forward;

	//押されている間はスタミナが減少する。
	if (g_pad[0]->IsPress(enButtonB) && notDash == false)
	{
		isDash = true;
		Stamin();
		moveSpeed.x *= 2.0f;
		moveSpeed.z *= 2.0f;
	}

	if (stamin <= 0.0f)
	{
		notDash = true;
	}

	if (stamin >= maxStamin)
	{
		notDash = false;
	}
		//押されてない間はスタミナが回復する。
	else {
		isDash = false;
		//スタミナの回復。
		stamin += 0.07f;
		if (stamin > maxStamin) {
			stamin = maxStamin;
		}
	}

	if (m_characterController.IsOnGround())
	{
		moveSpeed.y = 0.0f;
		jumpCount = 0;
	}

	else
	{
		moveSpeed.y -= 9.0f * 2.0;
	}

	if (jumpCount)
	{
		jump = false;
	}
	else if (jumpCount <= maxjumpCount)
	{
		jump = true;
	}

	if (jump)
	{
		if (g_pad[0]->IsTrigger(enButtonA))
		{
			moveSpeed.y = 460.0f;
			jumpCount++;
		}
	}

	m_position = m_characterController.Execute(moveSpeed, 1.0f / 60.0f);
	m_modelRender.SetPosition(m_position);
}

void Player::Rotation()
{
	if (fabsf(moveSpeed.x) >= 0.001f || fabsf(moveSpeed.z) >= 0.001f)
	{
		m_rot.SetRotationYFromDirectionXZ(moveSpeed);
		m_modelRender.SetRotation(m_rot);
	}
}

void Player::ManageState()
{
	if (m_characterController.IsOnGround() == false)
	{
		playerState = 1;
		return;
	}

	if (fabsf(moveSpeed.x) >= 0.001f || fabsf(moveSpeed.z) >= 0.001f)
	{
		playerState = 2;
		if (g_pad[0]->IsPress(enButtonB))
		{
			playerState = 3;
		}
	}
	else
	{
		playerState = 0;
	}
}

void Player::PlayAnimation()
{
	switch (playerState) {
	case 0:
		//待機モーション。
		m_modelRender.PlayAnimation(enAnimationClip_Idle);
		break;
	case 1:
		//ジャンプモーション。
		m_modelRender.PlayAnimation(enAnimationClip_Jump);
		break;
	case 2:
		//歩きモーション。
		m_modelRender.PlayAnimation(enAnimationClip_Walk);
		break;
	case 3:
		//走りモーション。
		m_modelRender.PlayAnimation(enAnimationClip_Run);
		break;
	}
}


void Player::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}