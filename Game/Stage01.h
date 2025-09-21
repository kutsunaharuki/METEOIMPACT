#pragma once
class Rock;
class Game;
class Stage01:public IGameObject
{
public:
	Stage01() {};
	~Stage01() {};
	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc);

	//void SetPosition(const Vector3& p);

	//enum EnStage {
	//	enStage,
	//	enStage2,
	//	enStage3,
	//	enStage4,
	//	enStage5,
	//	enStage6,
	//	enStage7,
	//	enStage8,
	//	enStage9,
	//	enStage_Num
	//};

	//Vector3 m_StagePos[enStage_Num] = {
	//	{    0.0f, 0.0f,   0.0f  },       //真ん中の座標。
	//	{ 300.0f, 0.0f,   0.0f   },       //右の座標。
	//	{ -300.0f, 0.0f,   0.0f  },       //左の座標。
	//	{ 0.0f, 0.0f, 300.0f     },       //真ん中から見て前の座標。
	//	{ 0.0f, 0.0f, -300.0f    },       //真ん中から見て後ろ方向の座標。
	//	{ 300.0f, 0.0f,  300.0f  },       //右斜め前の座標。
	//	{ -300.0f, 0.0f, 300.0f  },       //左斜め前の座標。
	//	{ 300.0f, 0.0f, -300.0f  },       //右斜め後ろの座標。
	//	{ -300.0f, 0.0f, -300.0f },       //左斜め後ろの座標。
	//};

	//ModelRender m_model[enStage_Num];

	//配列でまとめたものをEnumで保存。
	//Vector3 m_stPos[enStage_Num];

	PhysicsStaticObject physicsStaticObject;         //当たり判定。
	//PhysicsStaticObject physicsStaticObject2;        //当たり判定。
	//PhysicsStaticObject physicsStaticObject3;        //当たり判定。
	//PhysicsStaticObject physicsStaticObject4;        //当たり判定。
	//PhysicsStaticObject physicsStaticObject5;        //当たり判定。
	//PhysicsStaticObject physicsStaticObject6;        //当たり判定。
	//PhysicsStaticObject physicsStaticObject7;        //当たり判定。
	//PhysicsStaticObject physicsStaticObject8;        //当たり判定。
	//PhysicsStaticObject physicsStaticObject9;        //当たり判定。

	ModelRender m_stageRender;                      //ステージ1のモデル。
	//ModelRender m_stageRender2;                     //ステージ2のモデル。
	//ModelRender m_stageRender3;                     //ステージ3のモデル。
	//ModelRender m_stageRender4;                     //ステージ4のモデル。
	//ModelRender m_stageRender5;                     //ステージ5のモデル。
	//ModelRender m_stageRender6;                     //ステージ6のモデル。
	//ModelRender m_stageRender7;                     //ステージ7のモデル。
	//ModelRender m_stageRender8;                     //ステージ8のモデル。
	//ModelRender m_stageRender9;                     //ステージ9のモデル。

	Vector3 m_pos;
	/*Vector3 m_pos2;
	Vector3 m_pos3;
	Vector3 m_pos4;
	Vector3 m_pos5;
	Vector3 m_pos6;
	Vector3 m_pos7;
	Vector3 m_pos8;
	Vector3 m_pos9;*/

	Vector3 m_scale    = Vector3(2.0f, 2.0f, 2.0f); //ステージ1の座標。
	//Vector3 m_scale2   = Vector3(2.0f, 2.0f, 2.0f); //ステージ2の座標。
	//Vector3 m_scale3   = Vector3(2.0f, 2.0f, 2.0f); //ステージ3の座標。
	//Vector3 m_scale4   = Vector3(2.0f, 2.0f, 2.0f); //ステージ4の座標。
	//Vector3 m_scale5   = Vector3(2.0f, 2.0f, 2.0f); //ステージ5の座標。
	//Vector3 m_scale6   = Vector3(2.0f, 2.0f, 2.0f); //ステージ6の座標。
	//Vector3 m_scale7   = Vector3(2.0f, 2.0f, 2.0f); //ステージ7の座標。
	//Vector3 m_scale8   = Vector3(2.0f, 2.0f, 2.0f); //ステージ8の座標。
	//Vector3 m_scale9   = Vector3(2.0f, 2.0f, 2.0f); //ステージ9の座標。

	//std::vector<Rock*> m_rocks;
private:               
	Game* m_game = nullptr;
	//bool isHit = false;
};

