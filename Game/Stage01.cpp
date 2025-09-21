#include "stdafx.h"
#include "Stage01.h"
#include "Game.h"
#include "Rock.h"

namespace StageConfig
{
	//コンパイル時定数。
	//constexpr float OUT_STAGE = 80.0f;                 //近づいたらステージが消える値。
}

namespace
{	
	/*Vector3 Stage1=  { 0.0f, 0.0f,   0.0f     };
	Vector3 Stage2 = { 300.0f, 0.0f,   0.0f   };
	Vector3 Stage3 = { -300.0f, 0.0f,   0.0f  };
	Vector3 Stage4 = { 0.0f, 0.0f, 300.0f     };
	Vector3 Stage5 = { 0.0f, 0.0f, -300.0f    };
	Vector3 Stage6 = { 300.0f, 0.0f,  300.0f  };
	Vector3 Stage7 = { -300.0f, 0.0f, 300.0f  };
	Vector3 Stage8 = { 300.0f, 0.0f, -300.0f  };
	Vector3 Stage9 = { -300.0f, 0.0f, -300.0f };*/

	const float OUT_STAGE = 80.0f;
	const char* STAGE_PATH_1 = "Assets/modelData/Stage01.tkm";
	/*const char* STAGE_PATH_2 = "Assets/modelData/Stage02.tkm";
	const char* STAGE_PATH_3 = "Assets/modelData/Stage03.tkm";
	const char* STAGE_PATH_4 = "Assets/modelData/Stage04.tkm";
	const char* STAGE_PATH_5 = "Assets/modelData/Stage05.tkm";
	const char* STAGE_PATH_6 = "Assets/modelData/Stage06.tkm";
	const char* STAGE_PATH_7 = "Assets/modelData/Stage07.tkm";
	const char* STAGE_PATH_8 = "Assets/modelData/Stage08.tkm";
	const char* STAGE_PATH_9 = "Assets/modelData/Stage09.tkm";*/
}

bool Stage01::Start()
{
	//m_pos  = Stage1;
	//m_pos2 = Stage2;
	//m_pos3 = Stage3;
	//m_pos4 = Stage4;
	//m_pos5 = Stage5;
	//m_pos6 = Stage6;
	//m_pos7 = Stage7;
	//m_pos8 = Stage8;
	//m_pos9 = Stage9;

	////ステージ1個目。
	m_stageRender.Init(STAGE_PATH_1);
	m_stageRender.SetPosition(m_pos);
	m_stageRender.SetScale(m_scale);
	m_stageRender.Update();

	////ステージ2個目。
	//m_stageRender2.Init(STAGE_PATH_2);
	//m_stageRender2.SetPosition(m_pos2);
	//m_stageRender2.SetScale(m_scale2);
	//m_stageRender2.Update();

	////ステージ3個目。
	//m_stageRender3.Init(STAGE_PATH_3);
	//m_stageRender3.SetPosition(m_pos3);
	//m_stageRender3.SetScale(m_scale3);
	//m_stageRender3.Update();
	//
	////ステージ4個目。
	//m_stageRender4.Init(STAGE_PATH_4);
	//m_stageRender4.SetPosition(m_pos4);
	//m_stageRender4.SetScale(m_scale4);
	//m_stageRender4.Update();

	////ステージ5個目。
	//m_stageRender5.Init(STAGE_PATH_5);
	//m_stageRender5.SetPosition(m_pos5);
	//m_stageRender5.SetScale(m_scale5);
	//m_stageRender5.Update();

	////ステージ6個目。
	//m_stageRender6.Init(STAGE_PATH_6);
	//m_stageRender6.SetPosition(m_pos6);
	//m_stageRender6.SetScale(m_scale6);
	//m_stageRender6.Update();

	////ステージ7個目。
	//m_stageRender7.Init(STAGE_PATH_7);
	//m_stageRender7.SetPosition(m_pos7);
	//m_stageRender7.SetScale(m_scale7);
	//m_stageRender7.Update();

	////ステージ8個目。
	//m_stageRender8.Init(STAGE_PATH_8);
	//m_stageRender8.SetPosition(m_pos8);
	//m_stageRender8.SetScale(m_scale8);
	//m_stageRender8.Update();

	////ステージ9個目。
	//m_stageRender9.Init(STAGE_PATH_9);
	//m_stageRender9.SetPosition(m_pos9);
	//m_stageRender9.SetScale(m_scale9);
	//m_stageRender9.Update();

	////当たり判定の追加。
	physicsStaticObject.CreateFromModel(m_stageRender.GetModel(),
		m_stageRender.GetModel().GetWorldMatrix());

	//physicsStaticObject2.CreateFromModel(m_stageRender2.GetModel(),
	//	m_stageRender2.GetModel().GetWorldMatrix());

	//physicsStaticObject3.CreateFromModel(m_stageRender3.GetModel(),
	//	m_stageRender3.GetModel().GetWorldMatrix());

	//physicsStaticObject4.CreateFromModel(m_stageRender4.GetModel(),
	//	m_stageRender4.GetModel().GetWorldMatrix());

	//physicsStaticObject5.CreateFromModel(m_stageRender5.GetModel(),
	//	m_stageRender5.GetModel().GetWorldMatrix());

	//physicsStaticObject6.CreateFromModel(m_stageRender6.GetModel(),
	//	m_stageRender6.GetModel().GetWorldMatrix());

	//physicsStaticObject7.CreateFromModel(m_stageRender7.GetModel(),
	//	m_stageRender7.GetModel().GetWorldMatrix());

	//physicsStaticObject8.CreateFromModel(m_stageRender8.GetModel(),
	//	m_stageRender8.GetModel().GetWorldMatrix());

	//physicsStaticObject9.CreateFromModel(m_stageRender9.GetModel(),
	//	m_stageRender9.GetModel().GetWorldMatrix());

	//当たり判定の可視化。
	//PhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();
	
	m_game = FindGO<Game>("game");
	return true;
}

void Stage01::Update()
{
}

void Stage01::Render(RenderContext& rc)
{
	//ステージ1の描画。
	m_stageRender.Draw(rc);
	////ステージ2の描画。
	//m_stageRender2.Draw(rc);
	////ステージ3の描画。
	//m_stageRender3.Draw(rc);
	////ステージ4の描画
	//m_stageRender4.Draw(rc);
	////ステージ5の描画。
	//m_stageRender5.Draw(rc);
	////ステージ6の描画。
	//m_stageRender6.Draw(rc);
	////ステージ7の描画。
	//m_stageRender7.Draw(rc);
	////ステージ8の描画。
	//m_stageRender8.Draw(rc);
	////ステージ9の描画。
	//m_stageRender9.Draw(rc);
}