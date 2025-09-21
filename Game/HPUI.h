#pragma once
class Player;
class HPUI:public IGameObject
{
public:
	HPUI() {};
	~HPUI() {};
	bool Start()override;
	void Update();
	void Render(RenderContext& rc);

	float height = 30.0f;
	float wide   = 2000.0f;

	Vector3 m_position = Vector3(-800.0f, 480.0f, 0.0f);             //HPバーの表示座標。
	Vector3 m_scale    = Vector3(0.2f, 0.35f, 0.0f);                 //HPバーの大きさ。
	Vector2 m_pivot    = Vector2(0.0f, 0.5f);                        //HPの原点変更。
	//Vector3 m_pos      = Vector3(-400.0f, 340.0f, 0.0f);             //Frameの座標。
	//Vector3 m_scale2   = Vector3(0.35f, 1.0f, 0.5f);                 //Frameの大きさ。
	//Vector2 m_pivot2   = Vector2(0.5f, 0.0f);                        //Frameの原点。

	Player* m_player   = nullptr;
	
private:
	SpriteRender m_hpRender;
	SpriteRender m_hpFrameRender;
};

