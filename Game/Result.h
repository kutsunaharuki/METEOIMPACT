#pragma once
class Game;
class Result:public IGameObject
{
public:
	Result() {};
	~Result() {};
	bool Start()override;
	void Update();
	void Render(RenderContext& rc);

	void StartFadeIn()
	{
		m_state = enState_FadeOut;
	}

	void StartFadeOut()
	{
		m_state = enState_FadeIn;
	}

	float GetCurrentAlpha() const
	{
		return m_currentAlpha;
	}

	enum EnState {
		enState_FadeIn,//フェードイン。
		enState_FadeOut//フェードアウト。
	};

	EnState m_state = enState_FadeIn;
	float m_currentAlpha = 1.0f;
	SpriteRender m_resultRender;
	FontRender m_YfontRender;                                 //Yボタンを押したらスタートの表示。
	Vector3 m_position = Vector3(-400.0f, -260.0f, 0.0f);     //フォントの座標。
	Game* m_game = nullptr;
};

