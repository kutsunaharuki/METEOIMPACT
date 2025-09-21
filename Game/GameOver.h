#pragma once
class GameOver:public IGameObject
{
public:
	GameOver() {};
	~GameOver() {};
	bool Start()override;
	void Update();
	void Render(RenderContext& rc);

private:
	SpriteRender m_gameOver;
	FontRender m_YfontRender;
	Vector3 m_pos = Vector3(-300.0f, -200.0f, 0.0f);
	SoundSource* m_clickSe = nullptr;
};

