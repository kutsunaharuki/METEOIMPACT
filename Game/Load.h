#pragma once
class Game;
class Load:public IGameObject
{
public:
	Load() {};
	~Load() {};
	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc);
private:
	SpriteRender m_loadRender;
	float m_loadTimer = 0.0f;
	FontRender m_fontRender;
};

