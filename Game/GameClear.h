#pragma once
class GameClear:public IGameObject
{
public:
	GameClear() {};
	~GameClear() {};
	bool Start()override;
	void Update();
	void Render(RenderContext& rc);
private:
	SpriteRender m_gameClear;
	FontRender m_YfontRender;
	FontRender m_gameClearFontRender;
	Vector3 m_position = Vector3(300.0f, 400.0f, 0.0f);
	Vector3 m_pos = Vector3(-300.0f, -200.0f, 0.0f);
	SoundSource* m_clickSe = nullptr;
	
};

