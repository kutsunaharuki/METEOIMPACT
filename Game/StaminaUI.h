#pragma once
#include "DirectXMath.h"
class Player;
class StaminaUI:public IGameObject
{
public:
	StaminaUI() {};
	~StaminaUI() {};
	bool Start()override;
	void Update();
	void Render(RenderContext& rc);
	//bool CanDashStaminaNon0();
	//bool CanDashStaminaWait();
	//void ManageStamina();
	//スタミナ割合に応じた扇形の頂点を作成。
	//void CreateStaminaGauge(std::vector<Vertex>& verts);

	Vector3 m_position = Vector3(-800.0f, 420.0f, 0.0f);    //スタミナゲージの表示座標。
	Vector3 m_scale    = Vector3(0.45f, 0.3f, 0.0f);        //スタミナの大きさ。
	Vector2 m_pivot    = Vector2(0.0f, 0.5f);              //スタミナの原点。
	//Vector3 m_pos      = Vector3(300.0f, 100.0f, 0.0f);    //スタミナフレームの表示座標。

	const float wide = 2000.0f;                            //横(w)。
	const float height = 60.0f;                            //高さ(h)。

	//std::vector<Vertex> verts;                             //頂点データー。
	//VertexBuffer m_vertexBuffer;                           //頂点バッファ。

	Player* m_player = nullptr;

	SpriteRender m_staminaRender;
private:
	//SpriteRender m_staminaFrameRender;
	
};

